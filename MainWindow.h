#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QString>
#include <QStringList>
#include <deque>
#include "VoleMachine.h"

class QTableWidget;
class QTableWidgetItem;
class QLabel;
class QLineEdit;
class QPlainTextEdit;
class QPushButton;
class QComboBox;
class QFrame;

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    explicit MainWindow(QWidget* parent = nullptr);

private slots:
    void onBrowse();                       // choose a program file
    void onLoad();                         // load the chosen file at the start address
    void onLoadExample();                  // load one of the built-in examples
    void onStep();                         // run one instruction
    void onRun();                          // run until halt
    void onStepBack();                     // undo the last instruction
    void onReset();                        // restart the loaded program from the beginning
    void onToggleBase();                   // HEX <-> DEC
    void onSetPC();                        // change the program counter
    void onMemoryEdited(QTableWidgetItem* item);
    void onRegisterEdited(QTableWidgetItem* item);

private:
    // ---- building the window ----
    void buildUi();
    QFrame* makeCard(const QString& title, const QString& objectName, QWidget* body, QWidget** titleOut = nullptr);
    void setupShortcuts();

    // ---- logic helpers ----
    void loadText(const QString& programText, int startAddress, const QString& label);
    bool parseValue(const QString& text, int& out) const;
    QString fmt(int value) const;
    void pushLog(const QString& line);
    void refresh();                        // redraws everything from the machine
    void setStatusChip(const QString& text, const QString& background);
    bool canRun() const;

    // ---- the simulator itself ----
    VoleMachine machine;

    // ---- history (for "Step back") ----
    std::deque<MachineSnapshot> history;
    MachineSnapshot before;                // state before the last action (to highlight what changed)
    QStringList logLines;

    // ---- program info ----
    bool programLoaded;
    int  progStart;
    int  progEnd;
    QString lastText;                      // so Reset can reload the same program
    int  lastAddr;
    ExecutionStatus lastStatus;
    int  stepCount;
    bool hexMode;
    bool refreshing;

    // ---- widgets ----
    QLabel* statusChip;
    QLineEdit* fileEdit;
    QLineEdit* addrEdit;
    QComboBox* exampleBox;
    QPushButton* stepBtn;
    QPushButton* runBtn;
    QPushButton* backBtn;
    QPushButton* resetBtn;
    QPushButton* baseBtn;
    QLineEdit* pcEdit;
    QLabel* pcLabel;
    QLabel* irLabel;
    QLabel* stepsLabel;
    QLabel* explainLast;
    QLabel* explainNext;
    QTableWidget* memTable;
    QTableWidget* regTable;
    QPlainTextEdit* screenView;
    QPlainTextEdit* logView;
};

#endif