#include "MainWindow.h"
#include "Theme.h"
#include "Disassembler.h"
#include "HexUtils.h"

#include <QApplication>
#include <QComboBox>
#include <QFile>
#include <QFileDialog>
#include <QFont>
#include <QFrame>
#include <QHBoxLayout>
#include <QHeaderView>
#include <QLabel>
#include <QLineEdit>
#include <QMessageBox>
#include <QPlainTextEdit>
#include <QPushButton>
#include <QScrollArea>
#include <QScrollBar>
#include <QScreen>
#include <QGuiApplication>
#include <QShortcut>
#include <QStatusBar>
#include <QTableWidget>
#include <QTemporaryFile>
#include <QTextStream>
#include <QVBoxLayout>

namespace {
const int MAX_HISTORY   = 2000;      // how many steps "Step back" can undo
const int MAX_LOG_LINES = 500;       // how many lines the log keeps
const int MAX_RUN_STEPS = 100000;    // Run all stops after this many steps (infinite-loop guard)

QString hex2(int v) { return QString::fromStdString(byte_to_hex(v)); }

// Example programs (same format as the files the assignment describes)
struct Example { const char* name; const char* text; };
const Example EXAMPLES[] = {
    { "Add 5 + 7",
      "; Load 5 and 7, add them, show the result\n2005\n2107\n5201\n32FF\nC000\n" },
    { "OR / AND / XOR",
      "; R0=0F, R1=33  ->  OR, AND, XOR shown on the screen\n200F\n2133\n7201\n8301\n9401\n32FF\n33FF\n34FF\nC000\n" },
    { "Rotate right",
      "; 81 rotated right 2 times = 60\n2181\nA102\n31FF\nC000\n" },
    { "Counter loop",
      "; R1 counts up to 5 (R0), then shows it\n2005\n2100\n2201\n5112\nB10C\nB006\n31FF\nC000\n" },
    { "Float add",
      "; 38 + 38 as floating point\n2038\n2138\n6201\n32FF\nC000\n" },
};
const int EXAMPLE_COUNT = sizeof(EXAMPLES) / sizeof(EXAMPLES[0]);
}

// =====================================================================
//  Construction
// =====================================================================
MainWindow::MainWindow(QWidget* parent)
    : QMainWindow(parent),
      programLoaded(false), progStart(0), progEnd(0), lastAddr(0),
      lastStatus(ExecutionStatus::Running), stepCount(0),
      hexMode(true), refreshing(false)
{
    setWindowTitle("Vole Machine Simulator");
    QRect avail = QGuiApplication::primaryScreen()->availableGeometry();
    resize(qMin(1320, avail.width() - 40), qMin(900, avail.height() - 40));
    setStyleSheet(Theme::styleSheet());
    buildUi();
    setupShortcuts();
    before = machine.takeSnapshot();
    refresh();
    statusBar()->showMessage("Welcome! Load a program (or pick an example) to begin.");
}

QFrame* MainWindow::makeCard(const QString& title, const QString& objectName, QWidget* body, QWidget** titleOut)
{
    QFrame* card = new QFrame;
    card->setObjectName(objectName);
    QVBoxLayout* lay = new QVBoxLayout(card);
    lay->setContentsMargins(14, 10, 14, 12);
    lay->setSpacing(8);
    QLabel* t = new QLabel(title);
    t->setObjectName("cardTitle");
    lay->addWidget(t);
    if (body) lay->addWidget(body);
    if (titleOut) *titleOut = t;
    return card;
}

void MainWindow::buildUi()
{
    QWidget* root = new QWidget;
    root->setObjectName("root");
    root->setMinimumSize(1150, 800);          // under this size a scroll bar appears
    QScrollArea* scroll = new QScrollArea;
    scroll->setWidgetResizable(true);
    scroll->setFrameShape(QFrame::NoFrame);
    scroll->setWidget(root);
    setCentralWidget(scroll);
    QVBoxLayout* page = new QVBoxLayout(root);
    page->setContentsMargins(18, 14, 18, 10);
    page->setSpacing(12);

    // ---------- header ----------
    QHBoxLayout* header = new QHBoxLayout;
    QVBoxLayout* titles = new QVBoxLayout;
    QLabel* title = new QLabel("Vole Machine Simulator");
    title->setObjectName("appTitle");
    QLabel* hint = new QLabel("1) Load a program   2) Step or Run   3) Watch memory, registers and screen");
    hint->setObjectName("appHint");
    titles->addWidget(title);
    titles->addWidget(hint);
    header->addLayout(titles, 1);
    statusChip = new QLabel;
    header->addWidget(statusChip);
    page->addLayout(header);

    // ---------- main row ----------
    QHBoxLayout* row = new QHBoxLayout;
    row->setSpacing(12);
    page->addLayout(row, 1);

    // ===== LEFT column: load + run + PC =====
    QVBoxLayout* left = new QVBoxLayout;
    left->setSpacing(12);

    // -- Load card
    QWidget* loadBody = new QWidget;
    QVBoxLayout* lb = new QVBoxLayout(loadBody);
    lb->setContentsMargins(0, 0, 0, 0);
    lb->setSpacing(6);
    QHBoxLayout* fileRow = new QHBoxLayout;
    fileEdit = new QLineEdit;
    fileEdit->setPlaceholderText("program file (.txt)");
    fileEdit->setToolTip("The program file. Each line is one instruction like 2005. Text after ; is a comment.");
    QPushButton* browse = new QPushButton("Browse");
    browse->setToolTip("Choose a program file from your computer");
    fileRow->addWidget(fileEdit, 1);
    fileRow->addWidget(browse);
    lb->addLayout(fileRow);
    QHBoxLayout* addrRow = new QHBoxLayout;
    QLabel* addrLabel = new QLabel("Start address (even, hex):");
    addrEdit = new QLineEdit("00");
    addrEdit->setMaximumWidth(70);
    addrEdit->setToolTip("Where in memory the program is placed. Must be an even hex number: 00, 02, 04 ... FC");
    addrRow->addWidget(addrLabel, 1);
    addrRow->addWidget(addrEdit);
    lb->addLayout(addrRow);
    QPushButton* loadBtn = new QPushButton("Load program");
    loadBtn->setObjectName("primaryBtn");
    loadBtn->setToolTip("Read the file, check every instruction and put it in memory");
    lb->addWidget(loadBtn);
    QHBoxLayout* exRow = new QHBoxLayout;
    exampleBox = new QComboBox;
    for (int i = 0; i < EXAMPLE_COUNT; i++) exampleBox->addItem(EXAMPLES[i].name);
    exampleBox->setToolTip("Ready-made programs to try");
    QPushButton* exBtn = new QPushButton("Load example");
    exRow->addWidget(exampleBox, 1);
    exRow->addWidget(exBtn);
    lb->addLayout(exRow);
    left->addWidget(makeCard("1 · Load a program", "cardBlue", loadBody));

    // -- Run card
    QWidget* runBody = new QWidget;
    QVBoxLayout* rb = new QVBoxLayout(runBody);
    rb->setContentsMargins(0, 0, 0, 0);
    rb->setSpacing(6);
    QHBoxLayout* r1 = new QHBoxLayout;
    stepBtn = new QPushButton("Step (F10)");
    stepBtn->setToolTip("Run ONE instruction, then stop so you can look at the result");
    runBtn = new QPushButton("Run all (F5)");
    runBtn->setObjectName("pinkBtn");
    runBtn->setToolTip("Run the whole program until it halts");
    r1->addWidget(stepBtn);
    r1->addWidget(runBtn);
    rb->addLayout(r1);
    QHBoxLayout* r2 = new QHBoxLayout;
    backBtn = new QPushButton("Step back");
    backBtn->setToolTip("Undo the last instruction");
    resetBtn = new QPushButton("Restart");
    resetBtn->setToolTip("Reload the same program and start from the beginning");
    r2->addWidget(backBtn);
    r2->addWidget(resetBtn);
    rb->addLayout(r2);
    baseBtn = new QPushButton("Show: HEX");
    baseBtn->setToolTip("Switch all numbers between hexadecimal and decimal");
    rb->addWidget(baseBtn);
    stepsLabel = new QLabel("Steps run: 0");
    rb->addWidget(stepsLabel);
    left->addWidget(makeCard("2 · Run", "cardPink", runBody));

    // -- PC card
    QWidget* pcBody = new QWidget;
    QHBoxLayout* pb = new QHBoxLayout(pcBody);
    pb->setContentsMargins(0, 0, 0, 0);
    pcEdit = new QLineEdit;
    pcEdit->setMaximumWidth(70);
    pcEdit->setPlaceholderText("hex");
    pcEdit->setToolTip("New value for the program counter (even, below FC)");
    QPushButton* pcBtn = new QPushButton("Set PC");
    pb->addWidget(pcEdit);
    pb->addWidget(pcBtn, 1);
    left->addWidget(makeCard("Change the program counter", "cardBlue", pcBody));

    // -- tips card
    QLabel* tips = new QLabel(
        "Tips:\n"
        "• Double-click any memory cell or register value to edit it.\n"
        "• Pink cells = changed by the last step.\n"
        "• Blue cell = where the PC points (next instruction).\n"
        "• Address FF is the screen.");
    tips->setWordWrap(true);
    left->addWidget(makeCard("Help", "cardWhite", tips));
    left->addStretch(1);
    row->addLayout(left, 0);

    // ===== MIDDLE: memory =====
    memTable = new QTableWidget(16, 16);
    QStringList cols, rows;
    for (int i = 0; i < 16; i++) { cols << hex2(i).right(1); rows << hex2(i * 16); }
    memTable->setHorizontalHeaderLabels(cols);
    memTable->setVerticalHeaderLabels(rows);
    memTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memTable->verticalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    memTable->setSelectionMode(QAbstractItemView::NoSelection);
    memTable->setToolTip("Memory: 256 cells. Row = first hex digit of the address, column = second digit.");
    for (int a = 0; a < 256; a++) {
        QTableWidgetItem* it = new QTableWidgetItem("00");
        it->setTextAlignment(Qt::AlignCenter);
        if (a == 0xFF) it->setToolTip("FF is the screen: storing a value here shows it on the screen");
        memTable->setItem(a / 16, a % 16, it);
    }
    row->addWidget(makeCard("Memory (256 cells)", "cardWhite", memTable), 1);

    // ===== RIGHT: PC/IR, registers, screen =====
    QVBoxLayout* right = new QVBoxLayout;
    right->setSpacing(12);

    QHBoxLayout* pcir = new QHBoxLayout;
    pcLabel = new QLabel("00");
    pcLabel->setObjectName("valueBig");
    irLabel = new QLabel("----");
    irLabel->setObjectName("valueBig");
    pcir->addWidget(makeCard("PC (next instruction)", "cardPink", pcLabel));
    pcir->addWidget(makeCard("IR (last instruction)", "cardBlue", irLabel));
    right->addLayout(pcir);

    regTable = new QTableWidget(16, 3);
    regTable->setHorizontalHeaderLabels(QStringList() << "Reg" << "Value" << "Binary");
    regTable->verticalHeader()->setVisible(false);
    regTable->horizontalHeader()->setSectionResizeMode(QHeaderView::Stretch);
    regTable->verticalHeader()->setDefaultSectionSize(22);
    regTable->setSelectionMode(QAbstractItemView::NoSelection);
    regTable->setToolTip("The 16 registers. Double-click a value to change it.");
    for (int i = 0; i < 16; i++) {
        QTableWidgetItem* name = new QTableWidgetItem("R" + hex2(i).right(1));
        name->setFlags(name->flags() & ~Qt::ItemIsEditable);
        name->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem* val = new QTableWidgetItem("00");
        val->setTextAlignment(Qt::AlignCenter);
        QTableWidgetItem* bin = new QTableWidgetItem("00000000");
        bin->setFlags(bin->flags() & ~Qt::ItemIsEditable);
        bin->setTextAlignment(Qt::AlignCenter);
        regTable->setItem(i, 0, name);
        regTable->setItem(i, 1, val);
        regTable->setItem(i, 2, bin);
    }
    QFrame* regCard = makeCard("Registers", "cardWhite", regTable);
    regCard->setMinimumHeight(380);
    right->addWidget(regCard, 1);

    screenView = new QPlainTextEdit;
    screenView->setReadOnly(true);
    screenView->setToolTip("Everything the program stored at address FF");
    screenView->setMaximumHeight(110);
    right->addWidget(makeCard("Screen (address FF)", "cardLight", screenView));

    QWidget* rightWrap = new QWidget;
    rightWrap->setLayout(right);
    rightWrap->setMinimumWidth(400);
    rightWrap->setMaximumWidth(430);
    row->addWidget(rightWrap, 0);

    // ---------- bottom strip: explanation + log ----------
    QHBoxLayout* bottom = new QHBoxLayout;
    bottom->setSpacing(12);
    QWidget* exBody = new QWidget;
    QVBoxLayout* eb = new QVBoxLayout(exBody);
    eb->setContentsMargins(0, 0, 0, 0);
    explainLast = new QLabel("nothing executed yet");
    explainLast->setObjectName("explain");
    explainLast->setWordWrap(true);
    explainNext = new QLabel("no program loaded");
    explainNext->setObjectName("explainNext");
    explainNext->setWordWrap(true);
    QLabel* l1 = new QLabel("Last instruction:");
    QLabel* l2 = new QLabel("Next instruction:");
    eb->addWidget(l1);
    eb->addWidget(explainLast);
    eb->addWidget(l2);
    eb->addWidget(explainNext);
    QFrame* exCard = makeCard("What is the machine doing?", "cardBlue", exBody);
    exCard->setMinimumWidth(520);
    bottom->addWidget(exCard, 0);

    logView = new QPlainTextEdit;
    logView->setReadOnly(true);
    logView->setToolTip("Every instruction that was executed, newest at the bottom");
    bottom->addWidget(makeCard("Execution log", "cardPink", logView), 1);
    QWidget* bottomWrap = new QWidget;
    bottomWrap->setLayout(bottom);
    bottomWrap->setFixedHeight(220);
    page->addWidget(bottomWrap);

    // ---------- connections ----------
    connect(browse,   &QPushButton::clicked, this, &MainWindow::onBrowse);
    connect(loadBtn,  &QPushButton::clicked, this, &MainWindow::onLoad);
    connect(exBtn,    &QPushButton::clicked, this, &MainWindow::onLoadExample);
    connect(stepBtn,  &QPushButton::clicked, this, &MainWindow::onStep);
    connect(runBtn,   &QPushButton::clicked, this, &MainWindow::onRun);
    connect(backBtn,  &QPushButton::clicked, this, &MainWindow::onStepBack);
    connect(resetBtn, &QPushButton::clicked, this, &MainWindow::onReset);
    connect(baseBtn,  &QPushButton::clicked, this, &MainWindow::onToggleBase);
    connect(pcBtn,    &QPushButton::clicked, this, &MainWindow::onSetPC);
    connect(memTable, &QTableWidget::itemChanged, this, &MainWindow::onMemoryEdited);
    connect(regTable, &QTableWidget::itemChanged, this, &MainWindow::onRegisterEdited);
}

void MainWindow::setupShortcuts()
{
    QShortcut* f10 = new QShortcut(QKeySequence(Qt::Key_F10), this);
    connect(f10, &QShortcut::activated, this, &MainWindow::onStep);
    QShortcut* f5 = new QShortcut(QKeySequence(Qt::Key_F5), this);
    connect(f5, &QShortcut::activated, this, &MainWindow::onRun);
}

// =====================================================================
//  Small helpers
// =====================================================================
QString MainWindow::fmt(int value) const
{
    return hexMode ? hex2(value) : QString::number(value);
}

bool MainWindow::parseValue(const QString& text, int& out) const
{
    QString t = text.trimmed();
    if (t.isEmpty()) return false;
    if (hexMode) return hex_to_byte(t.toStdString(), out);
    bool ok = false;
    int v = t.toInt(&ok, 10);
    if (!ok || v < 0 || v > 255) return false;
    out = v;
    return true;
}

bool MainWindow::canRun() const
{
    return programLoaded && lastStatus == ExecutionStatus::Running && !machine.isHalted();
}

void MainWindow::pushLog(const QString& line)
{
    logLines << line;
    while (logLines.size() > MAX_LOG_LINES) logLines.removeFirst();
}

void MainWindow::setStatusChip(const QString& text, const QString& background)
{
    statusChip->setText("  " + text + "  ");
    statusChip->setStyleSheet(QString("background:%1; color:%2; border:2px solid %3; border-radius:14px;"
                                      "padding:4px 10px; font-weight:bold;")
                                  .arg(background, QString(Theme::ink), QString(Theme::blue1)));
}

// =====================================================================
//  Loading
// =====================================================================
void MainWindow::loadText(const QString& programText, int startAddress, const QString& label)
{
    // The core loader reads from a file, so we write the text to a temporary file first.
    QTemporaryFile tmp;
    if (!tmp.open()) {
        QMessageBox::warning(this, "Load failed", "Could not create a temporary file.");
        return;
    }
    QTextStream out(&tmp);
    out << programText;
    out.flush();
    tmp.flush();

    machine.resetAll();                              // fresh machine: no leftovers from an older program
    bool ok = machine.loadProgram(tmp.fileName().toStdString(), static_cast<uint8_t>(startAddress));
    if (!ok) {
        programLoaded = false;
        history.clear();
        logLines.clear();
        lastStatus = ExecutionStatus::Running;
        before = machine.takeSnapshot();
        refresh();
        QString why = QString::fromStdString(machine.getLoadError());
        statusBar()->showMessage("Load failed: " + why);
        QMessageBox::warning(this, "Could not load the program", why);
        return;
    }

    // find which cells hold the program (memory was empty before the load)
    int lo = -1, hi = -1;
    for (int a = 0; a < 256; a++) {
        if (machine.readMemory(static_cast<uint8_t>(a)) != 0) {
            if (lo < 0) lo = a;
            hi = a;
        }
    }
    progStart = startAddress;
    progEnd = (hi < 0) ? startAddress : ((hi % 2 == 0) ? hi + 1 : hi);
    (void)lo;

    programLoaded = true;
    lastText = programText;
    lastAddr = startAddress;
    lastStatus = ExecutionStatus::Running;
    stepCount = 0;
    history.clear();
    logLines.clear();
    before = machine.takeSnapshot();
    pushLog("Loaded " + label + " at " + hex2(startAddress));
    refresh();
    statusBar()->showMessage("Loaded " + label + ". Press Step or Run all.");
}

void MainWindow::onBrowse()
{
    QString path = QFileDialog::getOpenFileName(this, "Choose a Vole program", QString(),
                                                "Text files (*.txt);;All files (*)");
    if (!path.isEmpty()) fileEdit->setText(path);
}

void MainWindow::onLoad()
{
    int addr = 0;
    if (!hex_to_byte(addrEdit->text().trimmed().toStdString(), addr) || addr % 2 != 0 || addr > 0xFC) {
        QMessageBox::warning(this, "Start address",
                             "The start address must be an even hex number between 00 and FC (for example 00, 02, F0).");
        return;
    }
    QString path = fileEdit->text().trimmed();
    if (path.isEmpty()) {
        QMessageBox::information(this, "No file", "Press Browse to choose a program file first, or pick an example.");
        return;
    }
    QFile f(path);
    if (!f.open(QIODevice::ReadOnly | QIODevice::Text)) {
        QMessageBox::warning(this, "Cannot open file", "The file could not be opened:\n" + path);
        return;
    }
    QString text = QString::fromUtf8(f.readAll());
    loadText(text, addr, path.section('/', -1).section('\\', -1));
}

void MainWindow::onLoadExample()
{
    int addr = 0;
    if (!hex_to_byte(addrEdit->text().trimmed().toStdString(), addr) || addr % 2 != 0 || addr > 0xFC) addr = 0;
    int i = exampleBox->currentIndex();
    if (i < 0 || i >= EXAMPLE_COUNT) return;
    fileEdit->setText("(example) " + QString(EXAMPLES[i].name));
    loadText(QString::fromUtf8(EXAMPLES[i].text), addr, QString("example \"") + EXAMPLES[i].name + "\"");
}

// =====================================================================
//  Running
// =====================================================================
void MainWindow::onStep()
{
    if (!canRun()) return;
    before = machine.takeSnapshot();
    history.push_back(before);
    if (static_cast<int>(history.size()) > MAX_HISTORY) history.pop_front();

    uint8_t pcBefore = machine.getPC();
    ExecutionStatus st = machine.step();
    lastStatus = st;
    stepCount++;

    Instruction ir = machine.getIR();
    pushLog(hex2(pcBefore) + "   " + QString::fromStdString(ir.toString()) + "   "
            + QString::fromStdString(Disassembler::describe(ir)));
    refresh();

    if (st == ExecutionStatus::Invalid_Instruction)
        statusBar()->showMessage("Stopped: invalid instruction.");
    else if (st == ExecutionStatus::Invalid_Address)
        statusBar()->showMessage("Stopped: invalid jump address.");
    else if (st == ExecutionStatus::Halted)
        statusBar()->showMessage("Program halted.");
    else
        statusBar()->showMessage("Step done.");
}

void MainWindow::onRun()
{
    if (!canRun()) return;
    before = machine.takeSnapshot();                 // highlights = everything the run changed
    int count = 0;
    ExecutionStatus st = ExecutionStatus::Running;
    while (st == ExecutionStatus::Running && count < MAX_RUN_STEPS) {
        history.push_back(machine.takeSnapshot());
        if (static_cast<int>(history.size()) > MAX_HISTORY) history.pop_front();
        uint8_t pcBefore = machine.getPC();
        st = machine.step();
        Instruction ir = machine.getIR();
        pushLog(hex2(pcBefore) + "   " + QString::fromStdString(ir.toString()) + "   "
                + QString::fromStdString(Disassembler::describe(ir)));
        count++;
    }
    lastStatus = st;
    stepCount += count;
    refresh();

    if (st == ExecutionStatus::Running)
        statusBar()->showMessage("Stopped after " + QString::number(MAX_RUN_STEPS)
                                 + " steps. The program may be in an infinite loop.");
    else if (st == ExecutionStatus::Halted)
        statusBar()->showMessage("Program finished (" + QString::number(count) + " steps).");
    else if (st == ExecutionStatus::Invalid_Instruction)
        statusBar()->showMessage("Stopped: invalid instruction.");
    else
        statusBar()->showMessage("Stopped: invalid jump address.");
}

void MainWindow::onStepBack()
{
    if (history.empty()) return;
    machine.restoreSnapshot(history.back());
    history.pop_back();
    if (!logLines.isEmpty()) logLines.removeLast();
    if (stepCount > 0) stepCount--;
    lastStatus = ExecutionStatus::Running;           // we only ever step from a running state
    before = machine.takeSnapshot();
    refresh();
    statusBar()->showMessage("Went back one step.");
}

void MainWindow::onReset()
{
    if (lastText.isEmpty()) {
        machine.resetAll();
        programLoaded = false;
        history.clear();
        logLines.clear();
        stepCount = 0;
        lastStatus = ExecutionStatus::Running;
        before = machine.takeSnapshot();
        refresh();
        statusBar()->showMessage("Everything cleared.");
        return;
    }
    loadText(lastText, lastAddr, "the same program");
}

void MainWindow::onToggleBase()
{
    hexMode = !hexMode;
    baseBtn->setText(hexMode ? "Show: HEX" : "Show: DEC");
    refresh();
}

void MainWindow::onSetPC()
{
    int v = 0;
    if (!hex_to_byte(pcEdit->text().trimmed().toStdString(), v) || !machine.setPC(static_cast<uint8_t>(v))) {
        QMessageBox::warning(this, "Program counter", "The PC must be an even hex number below FC.");
        return;
    }
    refresh();
    statusBar()->showMessage("PC set to " + hex2(v));
}

// =====================================================================
//  Editing by double-click
// =====================================================================
void MainWindow::onMemoryEdited(QTableWidgetItem* item)
{
    if (refreshing || !item) return;
    int addr = item->row() * 16 + item->column();
    int v = 0;
    if (!parseValue(item->text(), v)) {
        statusBar()->showMessage(hexMode ? "Not a valid value. Use 1 or 2 hex digits (00-FF)."
                                         : "Not a valid value. Use a number from 0 to 255.");
        refresh();
        return;
    }
    before = machine.takeSnapshot();
    machine.editMemory(static_cast<uint8_t>(addr), static_cast<uint8_t>(v));
    refresh();
    statusBar()->showMessage("Memory " + hex2(addr) + " = " + fmt(v));
}

void MainWindow::onRegisterEdited(QTableWidgetItem* item)
{
    if (refreshing || !item || item->column() != 1) return;
    int index = item->row();
    int v = 0;
    if (!parseValue(item->text(), v)) {
        statusBar()->showMessage(hexMode ? "Not a valid value. Use 1 or 2 hex digits (00-FF)."
                                         : "Not a valid value. Use a number from 0 to 255.");
        refresh();
        return;
    }
    before = machine.takeSnapshot();
    machine.editRegister(static_cast<uint8_t>(index), static_cast<uint8_t>(v));
    refresh();
    statusBar()->showMessage("R" + hex2(index).right(1) + " = " + fmt(v));
}

// =====================================================================
//  Redraw everything from the machine
// =====================================================================
void MainWindow::refresh()
{
    refreshing = true;                               // so setText() below does not trigger the edit slots

    const QColor cWhite(Theme::white), cData(Theme::lightBlue), cProg(Theme::lightPink),
                 cChanged(Theme::pink), cPc(Theme::blue1), cInk(Theme::ink), cLight(Theme::white);
    const int pc = machine.getPC();
    const bool running = programLoaded && !machine.isHalted();

    // ----- memory -----
    for (int a = 0; a < 256; a++) {
        QTableWidgetItem* it = memTable->item(a / 16, a % 16);
        int v = machine.readMemory(static_cast<uint8_t>(a));
        it->setText(fmt(v));

        QColor bg = cWhite, fg = cInk;
        if (v != 0) bg = cData;
        if (programLoaded && a >= progStart && a <= progEnd) bg = cProg;
        if (v != before.memory[a]) bg = cChanged;
        if (running && (a == pc || a == pc + 1)) { bg = cPc; fg = cLight; }
        it->setBackground(QBrush(bg));
        it->setForeground(QBrush(fg));
    }

    // ----- registers -----
    for (int i = 0; i < 16; i++) {
        int v = machine.readRegister(static_cast<uint8_t>(i));
        regTable->item(i, 1)->setText(fmt(v));
        regTable->item(i, 2)->setText(QString::number(v, 2).rightJustified(8, '0'));
        QColor bg = cWhite;
        if (v != 0) bg = cData;
        if (v != before.registers[i]) bg = cChanged;
        for (int c = 0; c < 3; c++) {
            regTable->item(i, c)->setBackground(QBrush(bg));
            regTable->item(i, c)->setForeground(QBrush(cInk));
        }
    }

    // ----- PC / IR / explanation -----
    pcLabel->setText(hex2(pc));
    Instruction ir = machine.getIR();
    irLabel->setText(programLoaded && stepCount > 0 ? QString::fromStdString(ir.toString()) : "----");
    stepsLabel->setText("Steps run: " + QString::number(stepCount));

    if (programLoaded && stepCount > 0)
        explainLast->setText(QString::fromStdString(ir.toString()) + "   "
                             + QString::fromStdString(Disassembler::describe(ir)));
    else
        explainLast->setText("nothing executed yet");

    if (!programLoaded)
        explainNext->setText("no program loaded");
    else if (!running || pc > 0xFC)
        explainNext->setText("program finished");
    else {
        Instruction nx = Instruction::fromBytes(machine.readMemory(static_cast<uint8_t>(pc)),
                                                machine.readMemory(static_cast<uint8_t>(pc + 1)));
        explainNext->setText(QString::fromStdString(nx.toString()) + "   "
                             + QString::fromStdString(Disassembler::describe(nx)));
    }

    // ----- screen + log -----
    screenView->setPlainText(QString::fromStdString(machine.getScreenOutput()));
    logView->setPlainText(logLines.join("\n"));
    logView->verticalScrollBar()->setValue(logView->verticalScrollBar()->maximum());

    // ----- buttons + status chip -----
    stepBtn->setEnabled(canRun());
    runBtn->setEnabled(canRun());
    backBtn->setEnabled(!history.empty());
    resetBtn->setEnabled(true);

    if (!programLoaded)                                          setStatusChip("Ready", Theme::lightBlue);
    else if (lastStatus == ExecutionStatus::Invalid_Instruction) setStatusChip("Invalid instruction", Theme::pink);
    else if (lastStatus == ExecutionStatus::Invalid_Address)     setStatusChip("Invalid address", Theme::pink);
    else if (lastStatus == ExecutionStatus::Halted)              setStatusChip("Halted", Theme::lightPink);
    else                                                         setStatusChip("Running", Theme::blue2);

    refreshing = false;
}