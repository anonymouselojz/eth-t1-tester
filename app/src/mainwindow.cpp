/**
 * @file mainwindow.cpp
 * @brief Main window implementation
 */

#include "mainwindow.h"
#include "connectionwidget.h"
#include "testwidget.h"
#include "statswidget.h"
#include "logwidget.h"
#include <QMenuBar>
#include <QStatusBar>
#include <QMessageBox>
#include <QLabel>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
{
    setupUI();
    setupMenu();
    updateWindowTitle();

    // Initialize library
    if (!EthT1Wrapper::initialize()) {
        QMessageBox::critical(this, tr("Error"), tr("Failed to initialize ETH-T1 library"));
    }

    // Create wrapper with default 100Mbps
    m_wrapper = new EthT1Wrapper(EthT1Wrapper::Speed100, this);
    
    connect(m_wrapper, &EthT1Wrapper::stateChanged, 
            this, &MainWindow::onConnectionStateChanged);
    connect(m_wrapper, &EthT1Wrapper::statsUpdated,
            this, &MainWindow::onStatsUpdated);
    connect(m_wrapper, &EthT1Wrapper::errorOccurred,
            this, &MainWindow::onError);

    // Pass wrapper to child widgets
    m_connectionWidget->setWrapper(m_wrapper);
    m_testWidget->setWrapper(m_wrapper);
    m_statsWidget->setWrapper(m_wrapper);
}

MainWindow::~MainWindow()
{
    delete m_wrapper;
    EthT1Wrapper::cleanup();
}

void MainWindow::setupUI()
{
    setMinimumSize(900, 600);

    m_tabWidget = new QTabWidget(this);
    setCentralWidget(m_tabWidget);

    // Connection tab
    m_connectionWidget = new ConnectionWidget(this);
    m_tabWidget->addTab(m_connectionWidget, tr("Connection"));

    // Test tab
    m_testWidget = new TestWidget(this);
    m_tabWidget->addTab(m_testWidget, tr("Test"));

    // Statistics tab
    m_statsWidget = new StatsWidget(this);
    m_tabWidget->addTab(m_statsWidget, tr("Statistics"));

    // Log tab
    m_logWidget = new LogWidget(this);
    m_tabWidget->addTab(m_logWidget, tr("Log"));

    // Status bar
    QLabel *versionLabel = new QLabel(tr("Version: %1").arg(EthT1Wrapper::version()), this);
    statusBar()->addPermanentWidget(versionLabel);
}

void MainWindow::setupMenu()
{
    QMenu *fileMenu = menuBar()->addMenu(tr("&File"));
    
    QAction *exitAction = fileMenu->addAction(tr("E&xit"));
    exitAction->setShortcut(QKeySequence::Quit);
    connect(exitAction, &QAction::triggered, this, &QWidget::close);

    QMenu *helpMenu = menuBar()->addMenu(tr("&Help"));
    
    QAction *aboutAction = helpMenu->addAction(tr("&About"));
    connect(aboutAction, &QAction::triggered, [this]() {
        QMessageBox::about(this, tr("About ETH-T1 Tester"),
            tr("<h2>ETH-T1 Tester</h2>"
               "<p>Version %1</p>"
               "<p>A cross-platform test tool for 100BASE-T1 and 1000BASE-T1 communication.</p>"
               "<p>Supports PCAN, SocketCAN, and SLCAN interfaces.</p>")
            .arg(EthT1Wrapper::version()));
    });
}

void MainWindow::updateWindowTitle()
{
    setWindowTitle(tr("ETH-T1 Tester - %1").arg(EthT1Wrapper::version()));
}

void MainWindow::onConnectionStateChanged(EthT1Wrapper::State state)
{
    QString stateStr;
    switch (state) {
        case EthT1Wrapper::Disconnected: stateStr = tr("Disconnected"); break;
        case EthT1Wrapper::Connecting: stateStr = tr("Connecting..."); break;
        case EthT1Wrapper::Connected: stateStr = tr("Connected"); break;
        case EthT1Wrapper::Error: stateStr = tr("Error"); break;
    }
    statusBar()->showMessage(tr("State: %1").arg(stateStr), 3000);
}

void MainWindow::onStatsUpdated(const EthT1Stats &stats)
{
    Q_UNUSED(stats)
    // Stats are handled by StatsWidget
}

void MainWindow::onError(const QString &error)
{
    statusBar()->showMessage(tr("Error: %1").arg(error), 5000);
    m_logWidget->appendLog(tr("ERROR: %1").arg(error));
}
