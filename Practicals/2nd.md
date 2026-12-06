# **Experiment 2(a): Short Practical Explanation**

## **1. Creating a small LAN using Cisco Packet Tracer**

**Implementation:**

1. Opened Cisco Packet Tracer.
2. Added 4 PCs and 1 Cisco 2960 switch.
3. Connected all PCs to the switch using Copper Straight-Through cables.
4. Assigned unique IP addresses to each PC.

| PC  | IP Address  |
| --- | ----------- |
| PC0 | 192.168.1.1 |
| PC1 | 192.168.1.2 |
| PC2 | 192.168.1.3 |
| PC3 | 192.168.1.4 |

5. Set subnet mask to `255.255.255.0`.
6. Used the `ping` command to test connectivity between PCs.


## **2. Networking Commands**

Executed the following commands to understand network configuration and connectivity.

| Command               | Purpose                               |
| --------------------- | ------------------------------------- |
| `ping 192.168.1.1`    | Check connectivity                    |
| `ipconfig`            | Display IP configuration              |
| `arp -a`              | Display IP-to-MAC mapping             |
| `netstat -an`         | Display network connections and ports |
| `nbtstat -n`          | Display NetBIOS information           |
| `nslookup google.com` | Find domain IP address                |
| `route print`         | Display routing table                 |
| `tracert google.com`  | Trace packet route,shows intermidiate hops(roters)                   |
| `pathping google.com` | Analyse route and packet loss         |
| `nmap 192.168.1.1`    | Scan host ports   Nmap stands for Network Mapper.
Scans a target device to identify open ports and available services.            |

IP address identifies a device on the network.
MAC address identifies its network interface.
netbios-programming interface (API) that lets applications on different computers talk to each other over a local area network (LAN)




## **Experiment 2(b): Switch and Router Configuration**

**Aim:** Configure a switch and router using Cisco Packet Tracer and verify network connectivity.

### **1. Activities to perform**

1. Add **2 PCs, 1 Cisco 2960 switch, and 1 Cisco 2911 router**.
2. Connect using Copper Straight-Through cables:
   - PC0 Fa0 → Switch Fa0/1
   - PC1 Fa0 → Switch Fa0/2
   - Switch Gi0/1 → Router Gi0/0
3. Configure switch ports.
4. Configure router interface and IP address.
5. Assign IP addresses to both PCs.
6. Test connectivity using ping.

### **2. Switch commands**

```
enable
configure terminal
hostname S1
interface range fastEthernet 0/1-2
switchport mode access
no shutdown
exit
end
show vlan brief
show interfaces status
```

### **3. Router commands**

```
enable
configure terminal
hostname R1
interface gigabitEthernet 0/0
ip address 192.168.1.254 255.255.255.0
no shutdown
exit
end
show ip interface brief
show ip route
show running-config
```

### **4. PC IP configuration**

Go to **PC → Desktop → IP Configuration**.

| Setting         | PC0           | PC1           |
| --------------- | ------------- | ------------- |
| IP address      | 192.168.1.1   | 192.168.1.2   |
| Subnet mask     | 255.255.255.0 | 255.255.255.0 |
| Default gateway | 192.168.1.254 | 192.168.1.254 |

### **5. Connectivity testing**

Open PC0 → Desktop → Command Prompt.

```
ipconfig
ping 192.168.1.254
ping 192.168.1.2
```

**Expected result:**

- Router interface status: `up/up`
- PC0 can ping the router.
- PC0 can ping PC1.
- Successful replies confirm connectivity.

### **6. Important commands and purposes**

| Command                   | Purpose                  |
| ------------------------- | ------------------------ |
| `enable`                  | Privileged mode          |
| `configure terminal`      | Configuration mode       |
| `hostname S1/R1`          | Change device name       |
| `interface`               | Select interface         |
| `ip address`              | Assign router IP         |
| `no shutdown`             | Enable interface         |
| `show vlan brief`         | View VLANs and ports     |
| `show interfaces status`  | Check switch ports       |
| `show ip interface brief` | Check router interfaces  |
| `show ip route`           | View routing table       |
| `show running-config`     | View configuration       |
| `ping`                    | Test connectivity        |
| `ipconfig`                | View PC IP configuration |

**Result:** Successfully configured the switch and router, assigned IP addresses, connected network devices, and verified communication using ping.