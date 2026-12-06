हे घे, आपण Packet Tracer मध्ये जे practical केलं त्याचे short notes. वहीत लिहून ठेव.

## **Assignment: Subnetting and IP Addressing using Cisco Packet Tracer**

**1. Devices used:**

- 1 Router (2911)
- 2 Switches (2960)
- 4 PCs

**2. Connections:**

| From          | To            | Cable            |
| ------------- | ------------- | ---------------- |
| PC0 Fa0       | Switch0 Fa0/1 | Straight-through |
| PC1 Fa0       | Switch0 Fa0/2 | Straight-through |
| Switch0 G0/1  | Router G0/0   | Straight-through |
| Router G0/1   | Switch1 G0/1  | Straight-through |
| Switch1 Fa0/1 | PC2 Fa0       | Straight-through |
| Switch1 Fa0/2 | PC3 Fa0       | Straight-through |

**3. Subnetting:**

- Original Network: `192.168.1.0/24`
- New Subnet Mask: `255.255.255.192 (/26)`
- Total subnets: 4
- Usable hosts per subnet: 62
- We used 2 subnets.

**4. IP Address Configuration:**

| Device      | IP Address   | Gateway      |
| ----------- | ------------ | ------------ |
| Router G0/0 | 192.168.1.1  | —            |
| PC0         | 192.168.1.2  | 192.168.1.1  |
| PC1         | 192.168.1.3  | 192.168.1.1  |
| Router G0/1 | 192.168.1.65 | —            |
| PC2         | 192.168.1.66 | 192.168.1.65 |
| PC3         | 192.168.1.67 | 192.168.1.65 |

**5. Router Commands:**

```
enable
configure terminal

interface gigabitEthernet 0/0
ip address 192.168.1.1 255.255.255.192
no shutdown
exit

interface gigabitEthernet 0/1
ip address 192.168.1.65 255.255.255.192
no shutdown
exit

end
show ip interface brief
```

**6. Testing Commands:**

PC0 → PC2 (Different subnets):

```
ping 192.168.1.66
```

PC0 → PC1 (Same subnet):

```
ping 192.168.1.3
```

PC2 → PC3 (Same subnet):

```
ping 192.168.1.67
```
