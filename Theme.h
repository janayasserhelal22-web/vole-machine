#ifndef THEME_H
#define THEME_H
#include <QString>

// The five project colours + dark ink for text. Used by the style sheet and by the table cells.
namespace Theme {
    const char* const blue1     = "#4E8BC4";
    const char* const blue2     = "#96CBFC";
    const char* const lightBlue = "#C2E1FC";
    const char* const lightPink = "#FFC2D9";
    const char* const pink      = "#FF99BE";
    const char* const ink       = "#0F2740";
    const char* const white     = "#FFFFFF";

    inline QString styleSheet()
    {
        QString qss = R"(
QMainWindow, QWidget#root { background: @LB; }
QScrollArea { background: @LB; border: none; }
QLabel { color: @INK; }
QLabel#appTitle { font-size: 22px; font-weight: bold; }
QLabel#appHint  { font-size: 12px; }
QLabel#cardTitle { font-size: 15px; font-weight: bold; }
QLabel#valueBig { font-size: 26px; font-weight: bold; font-family: Consolas, "Courier New", monospace; }
QLabel#explain  { font-size: 15px; font-weight: bold; font-family: Consolas, "Courier New", monospace;
                  background: @W; border: 2px solid @LB; border-radius: 10px; padding: 8px 10px; }
QLabel#explainNext { font-size: 15px; font-weight: bold; font-family: Consolas, "Courier New", monospace;
                  background: @LP; border: 2px solid @P; border-radius: 10px; padding: 8px 10px; }

QFrame#cardBlue  { background: @B2;  border: 2px solid @B1; border-radius: 14px; }
QFrame#cardPink  { background: @LP;  border: 2px solid @P;  border-radius: 14px; }
QFrame#cardWhite { background: @W;   border: 2px solid @B2; border-radius: 14px; }
QFrame#cardLight { background: @LB;  border: 2px solid @B1; border-radius: 14px; }

QPushButton { background: @B2; color: @INK; border: 2px solid @B1; border-radius: 10px;
              padding: 8px 12px; font-weight: bold; min-height: 24px; }
QPushButton:hover    { background: @LB; }
QPushButton:pressed  { background: @B1; }
QPushButton:disabled { background: @LB; color: #5b7088; border-color: @B2; }
QPushButton#primaryBtn { background: @B1; }
QPushButton#primaryBtn:hover { background: @B2; }
QPushButton#pinkBtn { background: @P; border-color: @B1; }
QPushButton#pinkBtn:hover { background: @LP; }

QLineEdit, QComboBox { background: @W; color: @INK; border: 2px solid @B1; border-radius: 8px;
                       padding: 5px 8px; font-family: Consolas, "Courier New", monospace; }
QPlainTextEdit { background: @W; color: @INK; border: 2px solid @B1; border-radius: 8px;
                 font-family: Consolas, "Courier New", monospace; font-size: 14px; }

QTableWidget { background: @W; color: @INK; gridline-color: @LB; border: none;
               font-family: Consolas, "Courier New", monospace; font-weight: bold; }
QHeaderView::section { background: @LB; color: @INK; border: none; padding: 3px; font-weight: bold; }
QToolTip { background: @LP; color: @INK; border: 1px solid @P; }
QStatusBar { background: @B2; color: @INK; font-weight: bold; }
)";
        qss.replace("@LB", lightBlue).replace("@LP", lightPink).replace("@B1", blue1)
           .replace("@B2", blue2).replace("@P", pink).replace("@INK", ink).replace("@W", white);
        return qss;
    }
}
#endif