
#include "mainwindow.h"
#include "ui_mainwindow.h"
#include <QMessageBox>
#include <QDateTime>
#include <QDebug>

MainWindow::MainWindow(QWidget *parent)
    : QMainWindow(parent)
    , ui(new Ui::MainWindow)
    , bluetoothAgent(nullptr)
    , bluetoothSocket(nullptr)
    , serialPort(nullptr)
{
    ui->setupUi(this);

    setWindowTitle(QString::fromUtf8("SPP2VirtualCOM"));
    setWindowIcon(QIcon(":/favicon.ico"));
    // Initialize Bluetooth Discovery Agent
    bluetoothAgent = new QBluetoothDeviceDiscoveryAgent(this);
    connect(bluetoothAgent, &QBluetoothDeviceDiscoveryAgent::deviceDiscovered,
            this, &MainWindow::onBluetoothDeviceDiscovered);
    connect(bluetoothAgent, &QBluetoothDeviceDiscoveryAgent::finished,
            this, &MainWindow::onBluetoothScanFinished);

    // Initialize Bluetooth Socket
    bluetoothSocket = new QBluetoothSocket(QBluetoothServiceInfo::RfcommProtocol, this);
    connect(bluetoothSocket, &QBluetoothSocket::connected,
            this, &MainWindow::onBluetoothConnected);
    connect(bluetoothSocket, &QBluetoothSocket::disconnected,
            this, &MainWindow::onBluetoothDisconnected);
    connect(bluetoothSocket, &QBluetoothSocket::readyRead,
            this, &MainWindow::onBluetoothReadyRead);
    connect(bluetoothSocket, QOverload<QBluetoothSocket::SocketError>::of(&QBluetoothSocket::error),
            this, &MainWindow::onBluetoothError);

    // Initialize Serial Port
    serialPort = new QSerialPort(this);
    connect(serialPort, &QSerialPort::readyRead,
            this, &MainWindow::onSerialReadyRead);
    connect(serialPort, &QSerialPort::errorOccurred,
            this, &MainWindow::onSerialError);

    logMessage(QString::fromUtf8("程序启动成功"));
}

MainWindow::~MainWindow()
{
    if (bluetoothSocket && bluetoothSocket->state() == QBluetoothSocket::ConnectedState) {
        bluetoothSocket->disconnectFromService();
    }

    if (serialPort && serialPort->isOpen()) {
        serialPort->close();
    }

    delete ui;
}

// ==================== Bluetooth Implementation ====================

void MainWindow::on_btnScanBluetooth_clicked()
{
    ui->comboBoxBluetooth->clear();
    bluetoothDevices.clear();

    if (bluetoothAgent->isActive()) {
        bluetoothAgent->stop();
    }

    logMessage(QString::fromUtf8("开始扫描蓝牙SPP设备..."));
    ui->btnScanBluetooth->setEnabled(false);
    bluetoothAgent->start(QBluetoothDeviceDiscoveryAgent::ClassicMethod);
}

void MainWindow::onBluetoothDeviceDiscovered(const QBluetoothDeviceInfo &info)
{
    // Only add non-duplicate devices
    bool exists = false;
    for (const QBluetoothDeviceInfo &device : bluetoothDevices) {
        if (device.address() == info.address()) {
            exists = true;
            break;
        }
    }

    if (!exists) {
        bluetoothDevices.append(info);
        QString deviceName = info.name().isEmpty() ? QString::fromUtf8("Unknown device") : info.name();
        QString displayText = QString("%1 [%2]").arg(deviceName).arg(info.address().toString());
        ui->comboBoxBluetooth->addItem(displayText);
        logMessage(QString::fromUtf8("发现设备: %1").arg(displayText));
    }
}

void MainWindow::onBluetoothScanFinished()
{
    ui->btnScanBluetooth->setEnabled(true);
}

void MainWindow::on_btnConnectBluetooth_clicked()
{
    if (bluetoothSocket->state() == QBluetoothSocket::ConnectedState) {
        // Disconnect
        bluetoothSocket->disconnectFromService();
        ui->btnConnectBluetooth->setText(QString::fromUtf8("连接蓝牙"));
        logMessage(QString::fromUtf8("蓝牙已断开"));
        return;
    }

    int index = ui->comboBoxBluetooth->currentIndex();

    QBluetoothDeviceInfo device = bluetoothDevices.at(index);

    // SPP Service UUID
    static const QString sppUuid = "{00001101-0000-1000-8000-00805F9B34FB}";

    logMessage(QString::fromUtf8("正在连接...").arg(device.name()));

    bluetoothSocket->connectToService(device.address(), QBluetoothUuid(sppUuid));
}

void MainWindow::onBluetoothConnected()
{
    ui->btnConnectBluetooth->setText(QString::fromUtf8("断开蓝牙"));
    logMessage(QString::fromUtf8("Connected Success"));
}

void MainWindow::onBluetoothDisconnected()
{
    ui->btnConnectBluetooth->setText(QString::fromUtf8("连接蓝牙"));
    logMessage(QString::fromUtf8("蓝牙连接已断开"));
}

void MainWindow::onBluetoothReadyRead()
{
    QByteArray data = bluetoothSocket->readAll();
    logMessage(QString::fromUtf8("蓝牙接收: %1 字节").arg(data.size()));

    // Forward to Serial Port
    if (serialPort && serialPort->isOpen()) {
        qint64 written = serialPort->write(data);
        if (written == data.size()) {
            logMessage(QString::fromUtf8("已转发到串口: %1 字节").arg(written));
        } else {
            logMessage(QString::fromUtf8("串口发送失败，写入 %1/%2 字节").arg(written).arg(data.size()));
        }
    } else {

    }
}

void MainWindow::onBluetoothError(QBluetoothSocket::SocketError error)
{
    if (error != QBluetoothSocket::NoSocketError) {
        QString errorMsg = bluetoothSocket->errorString();
        logMessage(QString::fromUtf8("蓝牙错误: %1").arg(errorMsg));
        QMessageBox::critical(this, QString::fromUtf8("蓝牙错误"), errorMsg);
    }
}

// ==================== Serial Port Implementation ====================

void MainWindow::on_btnScanSerial_clicked()
{
    ui->comboBoxSerial->clear();

    QList<QSerialPortInfo> ports = QSerialPortInfo::availablePorts();


    for (int i = 0; i < ports.count(); ++i) {
        const QSerialPortInfo &info = ports.at(i);
        QString displayText = QString("%1 (%2)").arg(info.portName()).arg(info.description());
        ui->comboBoxSerial->addItem(displayText, info.portName());
        logMessage(QString::fromUtf8("发现串口: %1").arg(displayText));
    }
}

void MainWindow::on_btnConnectSerial_clicked()
{
    if (serialPort->isOpen()) {
        // Disconnect
        serialPort->close();
        ui->btnConnectSerial->setText(QString::fromUtf8("连接串口"));
        return;
    }

    if (ui->comboBoxSerial->currentIndex() < 0) {

        return;
    }

    QString portName = ui->comboBoxSerial->currentData().toString();
    serialPort->setPortName(portName);
    serialPort->setBaudRate(QSerialPort::Baud115200);
    serialPort->setDataBits(QSerialPort::Data8);
    serialPort->setParity(QSerialPort::NoParity);
    serialPort->setStopBits(QSerialPort::OneStop);
    serialPort->setFlowControl(QSerialPort::NoFlowControl);

    if (serialPort->open(QIODevice::ReadWrite)) {
        ui->btnConnectSerial->setText(QString::fromUtf8("断开串口"));

    } else {
        QString errorMsg = serialPort->errorString();
        logMessage(QString::fromUtf8("串口打开失败: %1").arg(errorMsg));
        QMessageBox::critical(this, QString::fromUtf8("串口错误"), errorMsg);
    }
}

void MainWindow::onSerialReadyRead()
{
    QByteArray data = serialPort->readAll();
    logMessage(QString::fromUtf8("串口接收: %1 字节").arg(data.size()));

    // Forward to Bluetooth
    if (bluetoothSocket && bluetoothSocket->state() == QBluetoothSocket::ConnectedState) {
        qint64 written = bluetoothSocket->write(data);
        if (written == data.size()) {
            logMessage(QString::fromUtf8("已转发到蓝牙: %1 字节").arg(written));
        } else {
            logMessage(QString::fromUtf8("蓝牙发送失败，写入 %1/%2 字节").arg(written).arg(data.size()));
        }
    } else {

    }
}

void MainWindow::onSerialError(QSerialPort::SerialPortError error)
{
    if (error != QSerialPort::NoError && error != QSerialPort::TimeoutError) {
        QString errorMsg = serialPort->errorString();
        logMessage(QString::fromUtf8("串口错误: %1").arg(errorMsg));
    }
}

// ==================== Helper Functions ====================

void MainWindow::logMessage(const QString &message)
{
    QString timestamp = QDateTime::currentDateTime().toString("hh:mm:ss");
    ui->textEditLog->append(QString("[%1] %2").arg(timestamp).arg(message));
}

