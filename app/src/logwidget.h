/**
 * @file logwidget.h
 * @brief Log display widget
 */

#ifndef LOGWIDGET_H
#define LOGWIDGET_H

#include <QWidget>

class QTextEdit;
class QPushButton;
class QCheckBox;

class LogWidget : public QWidget
{
    Q_OBJECT

public:
    explicit LogWidget(QWidget *parent = nullptr);

public slots:
    void appendLog(const QString &message);
    void clearLog();

private slots:
    void onClearClicked();
    void onSaveClicked();
    void onAutoScrollToggled(bool checked);

private:
    void setupUI();
    void addTimestampedLog(const QString &message);

    QTextEdit *m_logEdit = nullptr;
    QPushButton *m_clearBtn = nullptr;
    QPushButton *m_saveBtn = nullptr;
    QCheckBox *m_autoScrollCheck = nullptr;
};

#endif // LOGWIDGET_H
