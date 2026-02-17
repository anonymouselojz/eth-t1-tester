/**
 * @file logwidget.cpp
 * @brief Log widget implementation
 */

#include "logwidget.h"
#include <QVBoxLayout>
#include <QHBoxLayout>
#include <QTextEdit>
#include <QPushButton>
#include <QCheckBox>
#include <QFileDialog>
#include <QMessageBox>
#include <QDateTime>
#include <QTextStream>
#include <QFile>

LogWidget::LogWidget(QWidget *parent)
    : QWidget(parent)
{
    setupUI();
}

void LogWidget::setupUI()
{
    auto *mainLayout = new QVBoxLayout(this);

    // Log display
    m_logEdit = new QTextEdit(this);
    m_logEdit->setReadOnly(true);
    m_logEdit->setLineWrapMode(QTextEdit::WidgetWidth);
    m_logEdit->setStyleSheet("QTextEdit { font-family: monospace; font-size: 11px; }");
    mainLayout->addWidget(m_logEdit);

    // Controls
    auto *controlLayout = new QHBoxLayout();
    
    m_autoScrollCheck = new QCheckBox(tr("Auto-scroll"), this);
    m_autoScrollCheck->setChecked(true);
    controlLayout->addWidget(m_autoScrollCheck);

    controlLayout->addStretch();

    m_clearBtn = new QPushButton(tr("Clear"), this);
    connect(m_clearBtn, &QPushButton::clicked, this, &LogWidget::onClearClicked);
    controlLayout->addWidget(m_clearBtn);

    m_saveBtn = new QPushButton(tr("Save Log"), this);
    connect(m_saveBtn, &QPushButton::clicked, this, &LogWidget::onSaveClicked);
    controlLayout->addWidget(m_saveBtn);

    mainLayout->addLayout(controlLayout);
}

void LogWidget::appendLog(const QString &message)
{
    addTimestampedLog(message);
}

void LogWidget::clearLog()
{
    m_logEdit->clear();
}

void LogWidget::addTimestampedLog(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("yyyy-MM-dd hh:mm:ss.zzz");
    QString logLine = QString("[%1] %2").arg(timestamp, message);
    
    m_logEdit->append(logLine);
    
    if (m_autoScrollCheck->isChecked()) {
        m_logEdit->moveCursor(QTextCursor::End);
    }
}

void LogWidget::onClearClicked()
{
    clearLog();
}

void LogWidget::onSaveClicked()
{
    QString fileName = QFileDialog::getSaveFileName(this, tr("Save Log"),
        QString("eth-t1-log-%1.txt").arg(QDateTime::currentDateTime().toString("yyyyMMdd-hhmmss")),
        tr("Text Files (*.txt);;All Files (*)"));

    if (fileName.isEmpty()) return;

    QFile file(fileName);
    if (!file.open(QIODevice::WriteOnly | QIODevice::Text)) {
        QMessageBox::warning(this, tr("Error"), tr("Could not save log file."));
        return;
    }

    QTextStream stream(&file);
    stream << m_logEdit->toPlainText();
    file.close();

    QMessageBox::information(this, tr("Success"), tr("Log saved successfully."));
}

void LogWidget::onAutoScrollToggled(bool checked)
{
    if (checked) {
        m_logEdit->moveCursor(QTextCursor::End);
    }
}
