C++
#include <iostream>
#include <string>
#include <vector>
#include <map>

// Blockchain interface
class IBlockchain {
public:
    virtual std::string getBalance(std::string address) = 0;
    virtual bool sendTransaction(std::string from, std::string to, int amount) = 0;
};

// dApp interface
class IdApp {
public:
    virtual std::string getName() = 0;
    virtual void onTransaction(std::string from, std::string to, int amount) = 0;
};

// Minimalist dApp integrator
class dAppIntegrator {
private:
    IBlockchain* blockchain;
    std::map<std::string, IdApp*> dApps;

public:
    dAppIntegrator(IBlockchain* blockchain) : blockchain(blockchain) {}

    void adddApp(std::string name, IdApp* dApp) {
        dApps[name] = dApp;
    }

    void processTransaction(std::string from, std::string to, int amount) {
        blockchain->sendTransaction(from, to, amount);
        for (auto& dApp : dApps) {
            dApp.second->onTransaction(from, to, amount);
        }
    }
};

// Example dApp
class MydApp : public IdApp {
public:
    std::string getName() override {
        return "My dApp";
    }

    void onTransaction(std::string from, std::string to, int amount) override {
        std::cout << "My dApp received transaction: " << from << " -> " << to << " " << amount << std::endl;
    }
};

int main() {
    // Create blockchain instance (e.g. Ethereum, Bitcoin, etc.)
    class MyBlockchain : public IBlockchain {
    public:
        std::string getBalance(std::string address) override {
            return "100"; // hardcoded balance for demo purposes
        }

        bool sendTransaction(std::string from, std::string to, int amount) override {
            std::cout << "Transaction sent: " << from << " -> " << to << " " << amount << std::endl;
            return true;
        }
    } blockchain;

    // Create dApp integrator instance
    dAppIntegrator integrator(&blockchain);

    // Add dApp instances
    MydApp mydApp;
    integrator.adddApp("mydapp", &mydApp);

    // Process transaction
    integrator.processTransaction("0x123", "0x456", 10);

    return 0;
}