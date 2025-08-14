#include "BatchLinkedList.hpp"

int main() {
    try {
        BatchLinkedList inventory;
        inventory.runUI();
    } catch (const std::exception& e) {
        Logger::getInstance().logError("An unhandled exception occurred: " + std::string(e.what()));
        return 1;
    }
    return 0;
}