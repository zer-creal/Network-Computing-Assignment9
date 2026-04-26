# 网络计算作业9

## 项目概述

本项目包含两个任务：
1. **Task1**：ICMP PING客户端和服务器实现
2. **Task2**：DHCP服务器模拟

## Task1
### 使用方法

#### 客户端模式
```bash
# 默认发送4个数据包
Task1.exe -c <IP地址或域名>

# 自定义数据包数量
Task1.exe -c <IP地址或域名> <数量>
```

**示例：**
```bash
# Ping本地主机
Task1.exe -c 127.0.0.1

# Ping外部域名
Task1.exe -c baidu.com

# 发送10个数据包
Task1.exe -c 192.168.1.1 10
```

#### 服务器模式
```bash
# 启动ICMP服务器
Task1.exe -s
```

## Task2
### 注意事项
- **需要管理员权限** 服务器模式需要使用原始套接字
- **防火墙设置** 确保允许ICMP流量通过


### 使用方法

1. **运行模拟**：
   ```bash
   Task2.exe
   ```

2. **可用命令**：
   - `discover` - 发送DHCP DISCOVER消息
   - `request` - 发送DHCP REQUEST消息
   - `exit` - 退出模拟

### 示例输出

```
===== DHCP服务器模拟 =====
服务器配置分配IP：192.168.1.2
输入 'discover' 发送DHCP Discover
输入 'request' 发送DHCP Request
输入 'exit' 退出
========================

输入命令：discover
[SERVER] 收到DHCP DISCOVER来自 00:11:22:33:44:55
[SERVER] 事务ID: 3A7F2B1E
[SERVER] 发送DHCP OFFER
  - IP地址: 192.168.1.2
  - 子网掩码: 255.255.255.0
  - 网关: 192.168.1.1
  - DNS服务器: 8.8.8.8
  - 租期: 86400秒
  - 服务器ID: 192.168.1.1
  - 事务ID: 3A7F2B1E

输入命令：request
[SERVER] 收到DHCP REQUEST来自 00:11:22:33:44:55
[SERVER] 请求IP: 192.168.1.2
[SERVER] 事务ID: 5D9C8B7A
[SERVER] 发送DHCP ACK
  - IP地址: 192.168.1.2
  - 子网掩码: 255.255.255.0
  - 网关: 192.168.1.1
  - DNS服务器: 8.8.8.8
  - 租期: 86400秒
  - 服务器ID: 192.168.1.1
  - 事务ID: 5D9C8B7A
```




