# Adaptive Networking & Secure Media Transmission

## 📌 Overview

This project is a prototype networking system that demonstrates secure communication between remote devices and a central processing unit. It simulates how media frames can be transmitted over a network with encryption, authentication, and integrity verification.

The system is designed as part of an internship challenge to showcase understanding of networking concepts, packet design, and secure data transmission.

---

## 🧠 System Architecture

The system consists of two main components:

* **Sender (Data Producer)**
  Simulates a remote device that generates and sends media frames.

* **Receiver (Central Server)**
  Receives, decrypts, validates, and processes incoming data packets.

Communication is established using **TCP socket programming**.

---

## 🚀 Features

* 📡 TCP-based client-server communication
* 🔐 Data encryption using XOR algorithm
* 📦 Custom packet structure
* ✅ Data integrity verification using checksum
* 🔑 Authentication using predefined token
* 🔢 Sequence numbers for packet ordering
* 🧪 Simulated media frame transmission

---

## 📦 Packet Structure

Each packet follows the structure:

```
SenderID | SequenceNumber | AuthToken | Payload | Checksum
```

### Example:

```
Device01|1|SECRET123|FRAME_1|8392
```

### Fields Description:

* **SenderID** → Identifies the sender device
* **SequenceNumber** → Maintains order of packets
* **AuthToken** → Verifies sender authenticity
* **Payload** → Simulated media frame data
* **Checksum** → Ensures data integrity

---

## 🔐 Security Implementation

### Encryption

A lightweight XOR-based encryption is used:

* Same function is used for encryption and decryption
* Demonstrates secure transmission concept

> Note: XOR is used for demonstration purposes. In real-world systems, stronger encryption like AES should be used.

---

## 🧪 How It Works

1. Sender creates a packet with metadata and payload
2. Checksum is generated for integrity
3. Packet is encrypted
4. Encrypted packet is sent over TCP
5. Receiver decrypts the packet
6. Validates authentication token
7. Verifies checksum
8. Processes payload if valid

---

## ⚙️ Compilation & Execution (Windows)

### Step 1: Compile

```
g++ sender.cpp -o sender.exe -lws2_32 -mconsole
g++ receiver.cpp -o receiver.exe -lws2_32 -mconsole
```

### Step 2: Run

Open two terminals:

**Terminal 1 (Receiver):**

```
receiver.exe
```

**Terminal 2 (Sender):**

```
sender.exe
```

---

## ⚠️ Challenges & Solutions

| Challenge               | Solution                            |
| ----------------------- | ----------------------------------- |
| Data security           | Implemented XOR encryption          |
| Data integrity          | Used checksum validation            |
| Packet structure design | Used delimiter-based format         |
| Reliable delivery       | Used TCP protocol                   |
| Encoding issues         | Used ASCII output instead of emojis |

---

## 📈 Future Enhancements

* 🔐 AES encryption implementation
* 📹 Real-time video streaming using OpenCV
* 🔁 Packet retransmission mechanism
* 🧵 Multi-client support using threading
* 📊 Logging and monitoring system

---

## 🎯 Conclusion

This project successfully demonstrates a secure and reliable networking system using custom packet structuring, encryption, and validation techniques. It provides a strong foundation for building real-world secure media transmission systems.

---

## 👨‍💻 Author

**Jivesh Gupta**
B.Tech Computer Science (Final Year)

---