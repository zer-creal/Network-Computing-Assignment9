#include <iostream>
#include <string>
#include <cstdlib>
#include <ctime>

using namespace std;

struct DHCPMessage {
    string type;
    string clientMAC;
    string requestedIP;
    string transactionID;
};

class DHCPServer {
private:
    string fixedIP;
    string serverIP;
    string subnetMask;
    string gateway;
    string dnsServer;
    int leaseTime;

public:
    DHCPServer() {
        fixedIP = "192.168.1.2";
        serverIP = "192.168.1.1";
        subnetMask = "255.255.255.0";
        gateway = "192.168.1.1";
        dnsServer = "8.8.8.8";
        leaseTime = 86400;
    }

    string generateTransactionID() {
        string id = "";
        for (int i = 0; i < 8; i++) {
            id += "0123456789ABCDEF"[rand() % 16];
        }
        return id;
    }

    void handleDiscover(DHCPMessage& msg) {
        cout << "[SERVER] Received DHCP DISCOVER from " << msg.clientMAC << endl;
        cout << "[SERVER] Transaction ID: " << msg.transactionID << endl;
        
        cout << "[SERVER] Sending DHCP OFFER" << endl;
        cout << "  - IP Address: " << fixedIP << endl;
        cout << "  - Subnet Mask: " << subnetMask << endl;
        cout << "  - Gateway: " << gateway << endl;
        cout << "  - DNS Server: " << dnsServer << endl;
        cout << "  - Lease Time: " << leaseTime << " seconds" << endl;
        cout << "  - Server ID: " << serverIP << endl;
        cout << "  - Transaction ID: " << msg.transactionID << endl;
        cout << endl;
    }

    void handleRequest(DHCPMessage& msg) {
        cout << "[SERVER] Received DHCP REQUEST from " << msg.clientMAC << endl;
        cout << "[SERVER] Requested IP: " << msg.requestedIP << endl;
        cout << "[SERVER] Transaction ID: " << msg.transactionID << endl;
        
        if (msg.requestedIP == fixedIP) {
            cout << "[SERVER] Sending DHCP ACK" << endl;
            cout << "  - IP Address: " << fixedIP << endl;
            cout << "  - Subnet Mask: " << subnetMask << endl;
            cout << "  - Gateway: " << gateway << endl;
            cout << "  - DNS Server: " << dnsServer << endl;
            cout << "  - Lease Time: " << leaseTime << " seconds" << endl;
            cout << "  - Server ID: " << serverIP << endl;
            cout << "  - Transaction ID: " << msg.transactionID << endl;
        } else {
            cout << "[SERVER] Sending DHCP NAK" << endl;
            cout << "  - Transaction ID: " << msg.transactionID << endl;
        }
        cout << endl;
    }
};

int main() {
    srand(time(NULL));
    DHCPServer server;
    
    cout << "===== DHCP Server Simulation =====" << endl;
    cout << "Server configured to assign: 192.168.1.2" << endl;
    cout << "Type 'discover' to send DHCP Discover" << endl;
    cout << "Type 'request' to send DHCP Request" << endl;
    cout << "Type 'exit' to quit" << endl;
    cout << "====================================" << endl;
    cout << endl;
    
    string command;
    string clientMAC = "00:11:22:33:44:55";
    
    while (true) {
        cout << "Enter command: ";
        getline(cin, command);
        
        if (command == "exit") {
            break;
        } else if (command == "discover") {
            DHCPMessage msg;
            msg.type = "DISCOVER";
            msg.clientMAC = clientMAC;
            msg.transactionID = server.generateTransactionID();
            server.handleDiscover(msg);
        } else if (command == "request") {
            DHCPMessage msg;
            msg.type = "REQUEST";
            msg.clientMAC = clientMAC;
            msg.requestedIP = "192.168.1.2";
            msg.transactionID = server.generateTransactionID();
            server.handleRequest(msg);
        } else {
            cout << "Invalid command. Try 'discover', 'request', or 'exit'." << endl;
            cout << endl;
        }
    }
    
    cout << "DHCP Server simulation ended." << endl;
    return 0;
}