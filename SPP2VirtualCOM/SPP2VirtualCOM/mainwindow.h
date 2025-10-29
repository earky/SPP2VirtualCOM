
#ifndef MAINWINDOW_H
#define MAINWINDOW_H

#include <QMainWindow>
#include <QBluetoothDeviceDiscoveryAgent>
#include <QBluetoothSocket>
#include <QBluetoothDeviceInfo>
#include <QSerialPort>
#include <QSerialPortInfo>

QT_BEGIN_NAMESPACE
namespace Ui { class MainWindow; }
QT_END_NAMESPACE

class MainWindow : public QMainWindow
{
    Q_OBJECT

public:
    MainWindow(QWidget *parent = nullptr);
    ~MainWindow();

private slots:
    // 蓝牙相关槽函数
    void on_btnScanBluetooth_clicked();
    void on_btnConnectBluetooth_clicked();
    void onBluetoothDeviceDiscovered(const QBluetoothDeviceInfo &info);
    void onBluetoothScanFinished();
    void onBluetoothConnected();
    void onBluetoothDisconnected();
    void onBluetoothReadyRead();
    void onBluetoothError(QBluetoothSocket::SocketError error);

    // 串口相关槽函数
    void on_btnScanSerial_clicked();
    void on_btnConnectSerial_clicked();
    void onSerialReadyRead();
    void onSerialError(QSerialPort::SerialPortError error);

private:
    Ui::MainWindow *ui;

    // 蓝牙相关
    QBluetoothDeviceDiscoveryAgent *bluetoothAgent;
    QBluetoothSocket *bluetoothSocket;
    QList<QBluetoothDeviceInfo> bluetoothDevices;

    // 串口相关
    QSerialPort *serialPort;

    // 辅助函数
    void logMessage(const QString &message);
};

#endif // MAINWINDOW_H
