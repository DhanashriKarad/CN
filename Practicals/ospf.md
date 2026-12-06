# Assignment 5 – OSPF Practical Quick Reference

## 1. Wire Connections

**Devices:** 3 Routers (R1, R0, R2), 2 Switches, 4 PCs

| From | Port | To | Port | Cable |
|---|---|---|---|---|
| PC0 | Fa0 | Switch0 | Fa0/1 | Copper Straight-Through |
| PC1 | Fa0 | Switch0 | Fa0/2 | Copper Straight-Through |
| Switch0 | G0/1 | R1 | G0/0 | Copper Straight-Through |
| R1 | S0/0/0 | R0 | S0/0/0 | Serial DCE/DTE |
| R0 | S0/0/1 | R2 | S0/0/0 | Serial DCE/DTE |
| R2 | G0/0 | Switch1 | G0/1 | Copper Straight-Through |
| Switch1 | Fa0/1 | PC2 | Fa0 | Copper Straight-Through |
| Switch1 | Fa0/2 | PC3 | Fa0 | Copper Straight-Through |

## 2. PC IP Configuration

| PC | IP Address | Subnet Mask | Default Gateway |
|---|---|---|---|
| PC0 | 192.168.1.2 | 255.255.255.0 | 192.168.1.1 |
| PC1 | 192.168.1.3 | 255.255.255.0 | 192.168.1.1 |
| PC2 | 192.168.2.2 | 255.255.255.0 | 192.168.2.1 |
| PC3 | 192.168.2.3 | 255.255.255.0 | 192.168.2.1 |

## 3. Router R1 Commands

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

router ospf 1
router-id 1.1.1.1
network 192.168.1.0 0.0.0.255 area 0
network 10.0.0.0 0.0.0.3 area 0
end
```

## 4. Router R0 Commands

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

router ospf 1
router-id 2.2.2.2
network 10.0.0.0 0.0.0.3 area 0
network 10.0.0.4 0.0.0.3 area 0
end
```

## 5. Router R2 Commands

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

router ospf 1
router-id 3.3.3.3
network 192.168.2.0 0.0.0.255 area 0
network 10.0.0.4 0.0.0.3 area 0
end
```

## 6. Verification Commands

Run these commands in router CLI:

```text
show ip interface brief
show ip route
show ip protocols
show ip ospf neighbor
```

**Expected OSPF neighbor status:** FULL

## 7. Ping Testing

PC1 → PC2:

```text
ping 192.168.2.2
```

PC1 → PC3:

```text
ping 192.168.2.3
```

Successful result: 4 replies, 0% packet loss.

## 8. Simulation Mode

1. Click Simulation.
2. Click Add Simple PDU (envelope icon).
3. Select source PC1.
4. Select destination PC2.
5. Click Capture/Forward.
6. Observe packet path:

PC1 → Switch0 → R1 → R0 → R2 → Switch1 → PC2

## 9. Important Commands – Quick Meaning

| Command | Purpose |
|---|---|
| enable | Enter privileged mode |
| configure terminal | Enter configuration mode |
| hostname R1 | Change router name |
| interface ... | Select interface |
| ip address | Assign IP address |
| no shutdown | Activate interface |
| router ospf 1 | Start OSPF process |
| router-id | Set router ID |
| network | Advertise network in OSPF |
| end | Exit configuration mode |
| show ip interface brief | Check interface status |
| show ip route | Check routing table |
| show ip ospf neighbor | Check OSPF neighbors |
| ping | Test connectivity |

**Note:** `clock rate 64000` is configured only on the DCE end of a serial link, if required. Do not enter it on the DTE end.