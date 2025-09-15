#include <iostream>
#include <vector>
#include <string>
#include <iomanip> // For formatting output
#include <map>     // For suggestions and currencies
#include <limits>  // For numeric_limits

// Enum for payment methods
enum class PaymentMethod { Cash, Card };

// Enum for card types
enum class CardType { Visa, Mastercard };

// Enum for currencies, with GBP as first
enum class Currency { GBP, USD, EUR };

// Class representing an item in the vending machine
class Item {
private:
    std::string name;      // Name of the item
    double price_gbp;      // Price in GBP
    int stock;             // Available stock
    std::string category;  // Category for organisation (e.g., Hot Drinks, Cold Drinks, Snacks)

public:
    // Constructor to initialise item properties
    Item(std::string n, double p, int s, std::string cat) : name(n), price_gbp(p), stock(s), category(cat) {}

    // Getter for name
    std::string getName() const { return name; }

    // Getter for price in GBP
    double getPriceGBP() const { return price_gbp; }

    // Getter for stock
    int getStock() const { return stock; }

    // Getter for category
    std::string getCategory() const { return category; }

    // Method to dispense the item (reduce stock)
    bool dispense() {
        if (stock > 0) {
            stock--;
            return true;
        }
        return false;
    }
};

// Class representing the Vending Machine
class VendingMachine {
private:
    std::vector<Item> items;                        // List of all items
    std::map<std::string, std::vector<std::string>> suggestions; // Map for purchase suggestions based on category
    std::map<Currency, double> gbp_to_currency_rates; // Exchange rates: GBP to currency (e.g., 1 GBP = x USD)

    // Function to initialise items with given list
    void initializeItems() {
        // Hot Drinks (prices now in GBP, kept numerical values same for simplicity)
        items.emplace_back("Hot Chocolate", 2.50, 10, "Hot Drinks");
        items.emplace_back("Latte", 3.00, 10, "Hot Drinks");
        items.emplace_back("Americano", 2.75, 10, "Hot Drinks");
        items.emplace_back("Mint Tea", 2.00, 10, "Hot Drinks");
        items.emplace_back("Cappuccino", 3.25, 10, "Hot Drinks");

        // Cold Drinks
        items.emplace_back("Sparkling Water", 1.50, 15, "Cold Drinks");
        items.emplace_back("Still Water", 1.25, 15, "Cold Drinks");
        items.emplace_back("Coca Cola", 1.75, 15, "Cold Drinks");
        items.emplace_back("Fanta", 1.75, 15, "Cold Drinks");
        items.emplace_back("Sprite", 1.75, 15, "Cold Drinks");
        items.emplace_back("Pepsi", 1.75, 15, "Cold Drinks");

        // Snacks
        items.emplace_back("Popcorn", 2.00, 20, "Snacks");
        items.emplace_back("Snickers", 1.50, 20, "Snacks");
        items.emplace_back("Mars", 1.50, 20, "Snacks");
        items.emplace_back("Bounty", 1.50, 20, "Snacks");
    }

    // Function to initialise suggestions
    void initializeSuggestions() {
        // If buying a hot drink, suggest snacks
        suggestions["Hot Drinks"] = {"Popcorn", "Snickers", "Mars", "Bounty"};
    }

    // Function to initialize exchange rates (as of September 15, 2025)
    void initializeExchangeRates() {
        gbp_to_currency_rates[Currency::GBP] = 1.0;    // Base
        gbp_to_currency_rates[Currency::USD] = 1.3603; // 1 GBP = 1.3603 USD
        gbp_to_currency_rates[Currency::EUR] = 1.157;  // 1 GBP = 1.157 EUR
    }

    // Function to get currency symbol
    std::string getCurrencySymbol(Currency cur) const {
        switch (cur) {
            case Currency::GBP: return "£";
            case Currency::USD: return "$";
            case Currency::EUR: return "€";
            default: return "";
        }
    }

    // Function to validate card number (simple check)
    bool validateCard(const std::string& number, CardType type) const {
        if (number.empty()) return false;
        if (type == CardType::Visa) {
            if (number[0] != '4') return false;
            if (number.length() != 13 && number.length() != 16) return false;
        } else if (type == CardType::Mastercard) {
            if (number[0] != '5') return false;
            if (number.length() != 16) return false;
        }
        // Additional checks could be added, e.g., Luhn algorithm, but kept simple
        return true;
    }

public:
    // Constructor
    VendingMachine() {
        initializeItems();
        initializeSuggestions();
        initializeExchangeRates();
    }

    // Function to display the menu, grouped by category (prices in GBP)
    void displayMenu() const {
        std::cout << std::fixed << std::setprecision(2); // Format prices to 2 decimal places
        std::map<std::string, std::vector<const Item*>> categorizedItems;

        // Group items by category
        for (const auto& item : items) {
            categorizedItems[item.getCategory()].push_back(&item);
        }

        std::cout << "=== Vending Machine Menu (Prices in GBP) ===\n";
        int code = 1;
        for (const auto& cat : categorizedItems) {
            std::cout << "\n" << cat.first << ":\n";
            for (const auto& item : cat.second) {
                if (item->getStock() > 0) {
                    std::cout << code << ". " << item->getName() << " - £" << item->getPriceGBP() << " (Stock: " << item->getStock() << ")\n";
                } else {
                    std::cout << code << ". " << item->getName() << " - Out of Stock\n";
                }
                code++;
            }
        }
        std::cout << "0. Exit\n";
    }

    // Function to get user selection (returns index or -1 for exit)
    int getSelection() const {
        int code;
        std::cout << "\nEnter the code of the item you want (0 to exit): ";
        std::cin >> code;

        // Validate input
        if (std::cin.fail() || code < 0 || code > static_cast<int>(items.size())) {
            std::cin.clear(); // Clear error flag
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n'); // Ignore invalid input
            std::cout << "Invalid code. Please try again.\n";
            return -2; // Invalid
        }

        if (code == 0) return -1; // Exit
        return code - 1; // Return 0-based index
    }

    // Function to handle payment for an item
    bool handlePayment(const Item& item) {
        double price_gbp = item.getPriceGBP();
        std::cout << std::fixed << std::setprecision(2);
        std::cout << "Item: " << item.getName() << " costs £" << price_gbp << " GBP.\n";

        // Ask for payment method
        std::cout << "Select payment method: 1. Cash  2. Card: ";
        int method_choice;
        std::cin >> method_choice;
        if (std::cin.fail() || (method_choice != 1 && method_choice != 2)) {
            std::cin.clear();
            std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
            std::cout << "Invalid choice. Transaction cancelled.\n";
            return false;
        }

        PaymentMethod method = (method_choice == 1) ? PaymentMethod::Cash : PaymentMethod::Card;

        if (method == PaymentMethod::Card) {
            // Card payment
            std::cout << "Select card type: 1. Visa  2. Mastercard: ";
            int card_choice;
            std::cin >> card_choice;
            if (std::cin.fail() || (card_choice != 1 && card_choice != 2)) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid card type. Transaction cancelled.\n";
                return false;
            }
            CardType card_type = (card_choice == 1) ? CardType::Visa : CardType::Mastercard;

            std::cout << "Enter card number: ";
            std::string card_number;
            std::cin >> card_number;

            if (!validateCard(card_number, card_type)) {
                std::cout << "Invalid card number. Transaction cancelled.\n";
                return false;
            }

            std::cout << "Charged £" << price_gbp << " GBP to your " << (card_type == CardType::Visa ? "Visa" : "Mastercard") << " card.\n";
            std::cout << item.getName() << " dispensed.\n";
            std::cout << "No change (card payment).\n";
            return true;
        } else {
            // Cash payment
            std::cout << "Select currency: 1. GBP  2. USD  3. EUR: ";
            int cur_choice;
            std::cin >> cur_choice;
            if (std::cin.fail() || cur_choice < 1 || cur_choice > 3) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid currency. Transaction cancelled.\n";
                return false;
            }
            Currency currency = static_cast<Currency>(cur_choice - 1); // 0:GBP, 1:USD, 2:EUR

            double rate_gbp_to_cur = gbp_to_currency_rates[currency];
            double price_cur = price_gbp * rate_gbp_to_cur;
            std::string symbol = getCurrencySymbol(currency);
            std::cout << "Price in selected currency: " << symbol << price_cur << "\n";
            std::cout << "Enter amount to pay in " << symbol << ": ";
            double amount_cur;
            std::cin >> amount_cur;

            if (std::cin.fail() || amount_cur < 0) {
                std::cin.clear();
                std::cin.ignore(std::numeric_limits<std::streamsize>::max(), '\n');
                std::cout << "Invalid amount. Transaction cancelled.\n";
                return false;
            }

            double amount_gbp = amount_cur / rate_gbp_to_cur; // Convert to GBP

            if (amount_gbp < price_gbp) {
                std::cout << "Insufficient funds. You need at least " << symbol << price_cur << ". Transaction cancelled.\n";
                return false;
            }

            double change_gbp = amount_gbp - price_gbp;
            double change_cur = change_gbp * rate_gbp_to_cur;

            std::cout << item.getName() << " dispensed.\n";
            std::cout << "Change returned: " << symbol << change_cur << "\n";
            return true;
        }
    }

    // Function to suggest items based on purchased category
    void suggestItems(const std::string& category) {
        auto it = suggestions.find(category);
        if (it != suggestions.end()) {
            std::cout << "You might also like: ";
            for (const auto& sug : it->second) {
                std::cout << sug << " ";
            }
            std::cout << "\n";
        }
    }

    // Main loop to run the vending machine
    void run() {
        bool running = true;
        while (running) {
            displayMenu();
            int index = getSelection();
            if (index == -1) {
                running = false;
                std::cout << "Thank you for using the vending machine!\n";
                continue;
            } else if (index == -2) {
                continue; // Invalid, retry
            }

            Item& selectedItem = items[index];
            if (selectedItem.getStock() == 0) {
                std::cout << "Sorry, " << selectedItem.getName() << " is out of stock.\n";
                continue;
            }

            if (handlePayment(selectedItem)) {
                if (selectedItem.dispense()) {
                    suggestItems(selectedItem.getCategory());

                    // Ask if user wants to buy more
                    char choice;
                    std::cout << "Would you like to buy another item? (y/n): ";
                    std::cin >> choice;
                    if (choice != 'y' && choice != 'Y') {
                        running = false;
                        std::cout << "Thank you for your purchase!\n";
                    }
                }
            }
        }
    }
};

int main() {
    VendingMachine vm;
    vm.run();
    return 0;
}
