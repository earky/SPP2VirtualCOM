## 简介

SPP2VirtualCOMi用于连接经典蓝牙设备（比如HC-05），注意！！！当前版本仅能与SPP连接，不能与BLE设备连接（之后有时间更新BLE版本，例如HM-10），然后通过com0com的一对虚拟串口，对蓝牙数据进行转发。

SPP2VirtualCOM是使用的QT版本为5.15.1（不能使用6.0或以上版本，6.0以上版本QT未提供经典蓝牙连接）

## 准备工作

需要使用SPP2VirtualCOM，你首先需要下载com0com，对应的官网下载地址如下：

[Null-modem emulator download | SourceForge.net](https://sourceforge.net/projects/com0com/)

下载之后一路点点点就可以了，没有什么额外的操作。安装完以后需要打开设备管理器。

![1](/Source/1.png)

如图所示则安装成功，如果冒黄色感叹号，则**禁用驱动程序强制签名**就OK了，网上有很多解决方法，这里我试过有用的是关闭Sercue Boot，需要关闭该选项，可以在网上查一下你的电脑如何进入BIOS，在BIOS中可以关闭该选项。（无需担心关闭这个会对你的电脑造成什么危害，一堆战地6的玩家已经提前试过了）

安装完成之后下载SPP2VirtualCOM就可以使用了,SPP2VirtualCOM文件夹中为QT5源码，Beta文件夹中为exe程序。

## 使用教程

首先确保你的SPP设备与电脑配对成功，以下我全部使用ESP32_Test模拟SPP设备

![2](/Source/2.png)

连接成功之后打开软件，点击扫描SPP设备，并且连接对应的SPP设备

![2](/Source/3.png)

之后扫描串口，选择其中一个com0com虚拟串口进行连接，com0com会提供一对串口，我这里是COM18和COM19，选择其中一个串口，我们的上位机则选择另一个串口即可，我这里选择的是COM18，那么上位机则需要选择COM19，点击连接串口

![2](/Source/4.png)

这里我使用SSCOM来作为上位机接收数据，选择COM19，可以看到发送数据成功

![2](/Source/5.png)

这里再测试一下发送数据，可以看到ESP32成功接收到了数据

![2](/Source/6.png)