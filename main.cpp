#include <QApplication>
#include <QMainWindow>
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QLabel>
#include <QLineEdit>
#include <QPushButton>
#include <QTextEdit>
#include <QGroupBox>
#include <QComboBox>
#include <QFrame>
#include <sqlite3.h>
#include <vector>
#include <string>

// --- DATABASE LOGIC (Same as your original) ---
sqlite3* db = nullptr;
const char* dbPath = "attendance.db";

bool initDatabase() {
    sqlite3_open(dbPath, &db);
    const char* sql = "CREATE TABLE IF NOT EXISTS attendance(id TEXT PRIMARY KEY, name TEXT, status TEXT, timestamp DATETIME DEFAULT CURRENT_TIMESTAMP);";
    return sqlite3_exec(db, sql, nullptr, nullptr, nullptr) == SQLITE_OK;
}

bool insertAttendance(const std::string& id, const std::string& name, const std::string& status) {
    std::string sql = "INSERT OR REPLACE INTO attendance (id, name, status) VALUES ('"+id+"', '"+name+"', '"+status+"');";
    return sqlite3_exec(db, sql.c_str(), nullptr, nullptr, nullptr) == SQLITE_OK;
}

// --- MODERN UI CLASS ---
class AttendanceWindow : public QMainWindow {
    Q_OBJECT
public:
    AttendanceWindow(QWidget *parent = nullptr) : QMainWindow(parent) {
        setWindowTitle("Aesthetic Attendance Pro");
        resize(900, 750);

        // --- STYLING (The Aesthetic Part) ---
        this->setStyleSheet(
            "QMainWindow { background-color: #f8f9fa; }"
            "QLabel { color: #4a4a4a; font-family: 'Segoe UI'; font-size: 14px; }"
            "QGroupBox { border: none; background-color: white; border-radius: 20px; margin-top: 15px; font-weight: bold; color: #8e44ad; padding: 20px; }"
            "QLineEdit { background-color: #f1f3f5; border: 1px solid #e9ecef; border-radius: 10px; padding: 10px; color: #2d3436; }"
            "QLineEdit:focus { border: 2px solid #a29bfe; background-color: white; }"
            "QComboBox { background-color: #f1f3f5; border-radius: 10px; padding: 8px; border: 1px solid #e9ecef; }"
            "QPushButton { background-color: #a29bfe; color: white; border-radius: 12px; padding: 12px; font-weight: bold; font-size: 13px; }"
            "QPushButton:hover { background-color: #6c5ce7; }"
            "QPushButton#secondaryBtn { background-color: #fab1a0; }" // Soft Peach
            "QPushButton#viewBtn { background-color: #55efc4; color: #00b894; }" // Mint
            "QTextEdit { background-color: white; border: none; border-radius: 20px; padding: 15px; color: #636e72; line-height: 150%; font-size: 13px; }"
            );

        QWidget *centralWidget = new QWidget(this);
        setCentralWidget(centralWidget);
        QVBoxLayout *mainLayout = new QVBoxLayout(centralWidget);
        mainLayout->setContentsMargins(30, 30, 30, 30);
        mainLayout->setSpacing(20);

        // Header Section
        QLabel *titleLabel = new QLabel("✨ ATTENDANCE DASHBOARD");
        titleLabel->setStyleSheet("font-size: 28px; font-weight: 900; color: #6c5ce7; letter-spacing: 2px;");
        titleLabel->setAlignment(Qt::AlignCenter);
        mainLayout->addWidget(titleLabel);

        // --- TOP ROW: Two Cards ---
        QHBoxLayout *topRow = new QHBoxLayout();

        // Card 1: Mark Attendance
        QGroupBox *markCard = new QGroupBox(" MARK ENTRY ");
        QVBoxLayout *markLayout = new QVBoxLayout();
        inputStudentID = new QLineEdit(); inputStudentID->setPlaceholderText("Enter Student ID...");
        inputStudentName = new QLineEdit(); inputStudentName->setPlaceholderText("Full Name...");
        statusCombo = new QComboBox(); statusCombo->addItems({"Present", "Absent"});
        QPushButton *btnMark = new QPushButton("Confirm Attendance");

        markLayout->addWidget(new QLabel("Student Identity"));
        markLayout->addWidget(inputStudentID);
        markLayout->addWidget(inputStudentName);
        markLayout->addWidget(new QLabel("Current Status"));
        markLayout->addWidget(statusCombo);
        markLayout->addSpacing(10);
        markLayout->addWidget(btnMark);
        markCard->setLayout(markLayout);

        // Card 2: Search & Utility
        QGroupBox *utilCard = new QGroupBox(" QUICK SEARCH ");
        QVBoxLayout *utilLayout = new QVBoxLayout();
        inputSearchID = new QLineEdit(); inputSearchID->setPlaceholderText("Search Student ID...");
        QPushButton *btnSearch = new QPushButton("🔍 Run Search");
        QPushButton *btnClear = new QPushButton("Clear Fields");
        btnClear->setObjectName("secondaryBtn");

        utilLayout->addWidget(new QLabel("Lookup Database"));
        utilLayout->addWidget(inputSearchID);
        utilLayout->addWidget(btnSearch);
        utilLayout->addStretch();
        utilLayout->addWidget(btnClear);
        utilCard->setLayout(utilLayout);

        topRow->addWidget(markCard, 2); // Larger
        topRow->addWidget(utilCard, 1); // Smaller
        mainLayout->addLayout(topRow);

        // --- BOTTOM SECTION: Full Width Log ---
        QLabel *logHeader = new QLabel("RECENT ACTIVITY LOG");
        logHeader->setStyleSheet("font-weight: bold; color: #b2bec3; margin-top: 10px;");
        mainLayout->addWidget(logHeader);

        outputText = new QTextEdit();
        outputText->setReadOnly(true);
        mainLayout->addWidget(outputText);

        QPushButton *btnViewAll = new QPushButton("📂 FETCH ALL SYSTEM RECORDS");
        btnViewAll->setObjectName("viewBtn");
        btnViewAll->setStyleSheet("background-color: #dfe6e9; color: #636e72;");
        mainLayout->addWidget(btnViewAll);

        // Connections
        connect(btnMark, &QPushButton::clicked, this, &AttendanceWindow::onMarkAttendance);
        connect(btnClear, &QPushButton::clicked, this, &AttendanceWindow::onClear);
        connect(btnSearch, &QPushButton::clicked, this, &AttendanceWindow::onSearch);
        connect(btnViewAll, &QPushButton::clicked, this, &AttendanceWindow::onViewAll);
    }

private slots:
    void onMarkAttendance() {
        if (inputStudentID->text().isEmpty() || inputStudentName->text().isEmpty()) return;
        if (insertAttendance(inputStudentID->text().toStdString(), inputStudentName->text().toStdString(), statusCombo->currentText().toStdString())) {
            outputText->append("<p style='color:#6c5ce7;'><b>[ENTRY]</b> Marked <b>" + inputStudentName->text() + "</b> as " + statusCombo->currentText() + "</p>");
            onClear();
        }
    }

    void onClear() {
        inputStudentID->clear(); inputStudentName->clear(); statusCombo->setCurrentIndex(0);
    }

    void onSearch() {
        std::string id = inputSearchID->text().toStdString();
        sqlite3_stmt* stmt;
        std::string query = "SELECT name, status FROM attendance WHERE id = '"+id+"';";
        if (sqlite3_prepare_v2(db, query.c_str(), -1, &stmt, nullptr) == SQLITE_OK && sqlite3_step(stmt) == SQLITE_ROW) {
            QString name = (const char*)sqlite3_column_text(stmt, 0);
            QString status = (const char*)sqlite3_column_text(stmt, 1);
            outputText->append("<div style='background-color:#f1f3f5; padding:10px; border-radius:10px; color:#2d3436;'>"
                               "<b>🔍 SEARCH RESULT</b><br>Student: " + name + " | Status: " + status + "</div>");
        } else {
            outputText->append("<i style='color:#fab1a0;'>Record not found.</i>");
        }
        sqlite3_finalize(stmt);
    }

    void onViewAll() {
        outputText->clear();
        outputText->append("<b style='color:#6c5ce7; font-size:16px;'>SYSTEM ATTENDANCE ARCHIVE</b><br>");
        sqlite3_stmt* stmt;
        sqlite3_prepare_v2(db, "SELECT id, name, status FROM attendance ORDER BY timestamp DESC;", -1, &stmt, nullptr);
        while (sqlite3_step(stmt) == SQLITE_ROW) {
            QString row = QString("ID: %1 | <b>%2</b> | <span style='color:#00b894;'>%3</span>")
            .arg((const char*)sqlite3_column_text(stmt, 0))
                .arg((const char*)sqlite3_column_text(stmt, 1))
                .arg((const char*)sqlite3_column_text(stmt, 2));
            outputText->append(row);
        }
        sqlite3_finalize(stmt);
    }

private:
    QLineEdit *inputStudentID, *inputStudentName, *inputSearchID;
    QComboBox *statusCombo;
    QTextEdit *outputText;
};

int main(int argc, char *argv[]) {
    QApplication app(argc, argv);
    if (!initDatabase()) return -1;
    AttendanceWindow window;
    window.show();
    return app.exec();
}

#include "main.moc"
