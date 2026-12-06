# Assignment 9 – Dynamic Routing Deployment via RIP

## 1. Aim

To configure and deploy dynamic routing using RIPv2 (Routing Information Protocol Version 2) in Cisco Packet Tracer.

## 2. Topology

Devices:
- 3 Routers: R1, R0, R2
- 2 Switches: Switch0, Switch1
- 4 PCs: PC0, PC1, PC2, PC3

```text
PC0 ----\
         Switch0 ---- R1
PC1 ----/              |
                       | Serial
                       R0
                       | Serial
                       R2 ---- Switch1 ---- PC2
                                      \----- PC3
```

## 3. Wire Connections

| From | Port | To | Port | Cable |
|---|---|---|---|---|
| PC0 | Fa0 | Switch0 | Fa0/1 | Copper Straight-Through |
| PC1 | Fa0 | Switch0 | Fa0/2 | Copper Straight-Through |
| Switch0 | G0/1 | R1 | G0/0 | Copper Straight-Through |
| R1 | S0/0/0 | R0 | S0/0/0 | Serial |
| R0 | S0/0/1 | R2 | S0/0/0 | Serial |
| R2 | G0/0 | Switch1 | G0/1 | Copper Straight-Through |
| Switch1 | Fa0/1 | PC2 | Fa0 | Copper Straight-Through |
| Switch1 | Fa0/2 | PC3 | Fa0 | Copper Straight-Through |

## 4. IP Address Configuration

### PC Configuration

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.0 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.0 | 192.168.1.1 |
| PC2 | 192.168.2.2 | 255.255.255.0 | 192.168.2.1 |
| PC3 | 192.168.2.3 | 255.255.255.0 | 192.168.2.1 |

### Router Interface Configuration

| Router | Interface | IP Address | Subnet Mask |
|---|---|---|---|
| R1 | G0/0 | 192.168.1.1 | 255.255.255.0 |
| R1 | S0/0/0 | 10.0.0.1 | 255.255.255.252 |
| R0 | S0/0/0 | 10.0.0.2 | 255.255.255.252 |
| R0 | S0/0/1 | 10.0.0.5 | 255.255.255.252 |
| R2 | S0/0/0 | 10.0.0.6 | 255.255.255.252 |
| R2 | G0/0 | 192.168.2.1 | 255.255.255.0 |

## 5. Router R1 Configuration

```text
enable
configure terminal
hostname R1

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.0
no shutdown
exit

interface serial 0/0/0
ip address 10.0.0.1 255.255.255.252
no shutdown
exit

router rip
version 2
no auto-summary
network 192.168.1.0
network 10.0.0.0
end
```

## 6. Router R0 Configuration

```text
enable
configure terminal
hostname R0

interface serial 0/0/0
ip address 10.0.0.2 255.255.255.252
no shutdown
exit

interface serial 0/0/1
ip address 10.0.0.5 255.255.255.252
no shutdown
exit

router rip
version 2
no auto-summary
network 10.0.0.0
end
```

## 7. Router R2 Configuration

```text
enable
configure terminal
hostname R2

interface gigabitEthernet 0/0
ip address 192.168.2.1 255.255.255.0
no shutdown
exit

interface serial 0/0/0
ip address 10.0.0.6 255.255.255.252
no shutdown
exit

router rip
version 2
no auto-summary
network 192.168.2.0
network 10.0.0.0
end
```

## 8. Verification Commands

Run these commands on the routers:

```text
show ip interface brief
show ip protocols
show ip route
```

### Expected result

In the routing table, look for routes marked with **R**.

Example:

```text
R 192.168.2.0/24
```

R = Route learned through RIP.

## 9. Ping Testing

On PC1, open Desktop → Command Prompt.

Test PC1 to PC2:

```text
ping 192.168.2.2
```

Test PC1 to PC3:

```text
ping 192.168.2.3
```

Expected result: Successful replies with 0% packet loss.

## 10. Simulation Mode

1. Click Simulation.
2. Select Add Simple PDU (envelope icon).
3. Select PC1 as the source.
4. Select PC2 as the destination.
5. Click Capture/Forward.
6. Observe the packet path:

PC1 → Switch0 → R1 → R0 → R2 → Switch1 → PC2

## 11. Important RIP Commands and Their Meaning

| Command | Purpose |
|---|---|
| enable | Enter privileged mode |
| configure terminal | Enter configuration mode |
| interface | Select router interface |
| ip address | Assign IP address |
| no shutdown | Activate interface |
| router rip | Enable RIP routing |
| version 2 | Enable RIPv2 |
| no auto-summary | Disable automatic summarization |
| network | Advertise a directly connected network in RIP |
| end | Exit configuration mode |
| show ip interface brief | Check interface status |
| show ip protocols | Check RIP configuration |
| show ip route | View routing table |
| ping | Test connectivity |

## 12. Important Viva Points

**Q1. What is RIP?**

RIP stands for Routing Information Protocol. It is a distance-vector dynamic routing protocol.

**Q2. Which version did we use?**

We used RIPv2.

**Q3. What is the metric used by RIP?**

Hop count.

**Q4. What is the maximum hop count?**

15 hops. A metric of 16 means the destination is unreachable.

**Q5. What is the administrative distance of RIP?**

120.

**Q6. How often does RIP send updates?**

Normally every 30 seconds.

**Q7. What is the difference between RIPv1 and RIPv2?**

RIPv1 is classful and does not support VLSM. RIPv2 is classless and supports VLSM and authentication.

**Q8. How do we identify RIP routes?**

Routes learned through RIP are marked with the letter R in the routing table.

## 13. OSPF vs RIP

| Feature | RIP | OSPF |
|---|---|---|
| Type | Distance Vector | Link State |
| Metric | Hop Count | Cost |
| Maximum hops | 15 | No 15-hop limit |
| Algorithm | Bellman-Ford | Dijkstra |
| Updates | Periodic | Triggered/periodic link-state advertisements |
| Configuration | Simple | More complex |
| Administrative Distance | 120 | 110 |

**Result:** Successfully configured dynamic routing using RIPv2 and verified connectivity between PCs on different networks.