#include <iostream>
#include <vector>
#include <string>
// #include <limits> // Removed
// #include <algorithm> // Removed

using namespace std;

// Forward declarations
class Product;
class Person;

// Global list to store all registered users
vector<Person*> userAccounts;
Person* currentLoggedInUser = nullptr;

// A large enough number for cin.ignore buffer clearing
const int IGNORE_BUFFER_SIZE = 4096;


// Product class
class Product {
private:
    int id;
    string name;
    double price;
    static int productcount;

public:
    Product(int pid, string pname, double price) : id(pid), name(pname), price(price) {
        productcount++;
    }

    double getPrice() const { return price; }
    string getName() const { return name; }
    int getId() const { return id; }

    void display() const {
        cout << "ID: " << id << " | Name: " << name << " | Price: $" << price << endl;
    }

    friend void displayProductDetails(const Product& p);
    static int getProductCount() { return productcount; }
};

int Product::productcount = 0;

void displayProductDetails(const Product& p) {
    cout << "Product Name: " << p.name << ", Price: $" << p.price << endl;
}

// Base class Person
class Person {
protected:
    string name;
    string email;
    int phonenumber;
    string username;
    string password;

public:
    Person(string n, string e, int pn, string uname, string pwd)
        : name(n), email(e), phonenumber(pn), username(uname), password(pwd) {}

    virtual ~Person() {}

    string getUsername() const { return username; }
    bool checkPassword(const string& pwd) const { return password == pwd; }
    string getName() const { return name; }

    virtual void display() const = 0;
    virtual string getRole() const = 0;
};

// Payment class
class Payment {
private:
    string method;
    double amount;
public:
    Payment(string m, double amt) : method(m), amount(amt) {}

    bool process() const {
        cout << "\nProcessing payment of $" << amount << " via " << method << "...\n";
        if (method != "Credit Card" && method != "Debit Card" && method != "PayPal") {
            throw "Unsupported payment method.";
        }
        cout << "Payment successful!\n";
        return true;
    }
};

// Order class
class Order {
private:
    static int orderCounter;
    int orderId;
    string customerName;
    vector<Product> items;
    double totalAmount;
public:
    Order(string cname, const vector<Product>& cart, double total)
        : customerName(cname), items(cart), totalAmount(total) {
        orderId = ++orderCounter;
    }

    void displayOrder() const {
        cout << "\n--- Order Summary ---\n";
        cout << "Order ID: " << orderId << "\nCustomer: " << customerName << "\n";
        cout << "Items:\n";
        for (const auto& item : items) {
            item.display();
        }
        cout << "Total Amount: $" << totalAmount << "\n";
        cout << "---------------------\n";
    }
    static int getOrderCount() { return orderCounter; }
};

int Order::orderCounter = 0;

// Customer class
class Customer : public Person {
private:
    vector<Product> cart;
public:
    Customer(string n, string e, int pn, string uname, string pwd)
        : Person(n, e, pn, uname, pwd) {}

    void addToCart(const Product& product) {
        cart.push_back(product);
        cout << product.getName() << " added to cart.\n";
    }

    void viewCart() const {
        if (cart.empty()) {
            cout << "Cart is empty.\n";
            return;
        }
        cout << "\n--- Cart Contents ---\n";
        for (const auto& item : cart) {
            item.display();
        }
        cout << "---------------------\n";
    }

    void checkout() {
        if (cart.empty()) {
            cout << "Cart is empty. Add items before checkout.\n";
            return;
        }

        double total = 0;
        for (const auto& item : cart) {
            total += item.getPrice();
        }

        cout << "\nSelect Payment Method:\n";
        cout << "1. Credit Card\n2. Debit Card\n3. PayPal\nEnter choice: ";
        int choice;
        cin >> choice;

        if (cin.fail()) {
            cin.clear();
            cin.ignore(IGNORE_BUFFER_SIZE, '\n');
            throw "Invalid input. Please enter a number.";
        }
        cin.ignore(IGNORE_BUFFER_SIZE, '\n'); // Consume newline

        string method;
        switch (choice) {
            case 1: method = "Credit Card"; break;
            case 2: method = "Debit Card"; break;
            case 3: method = "PayPal"; break;
            default: throw "Invalid payment method selected.";
        }

        Payment payment(method, total);
        if (payment.process()) {
            Order order(name, cart, total);
            order.displayOrder();
            cart.clear();
        } else {
            cout << "Payment failed. Please try again.\n";
        }
    }

    void display() const override {
        cout << "Customer Name: " << name << ", Email: " << email << ", Phone Number: " << phonenumber << endl;
        cout << "Username: " << username << endl;
    }

    string getRole() const override { return "customer"; }
};

// Admin class
class Admin : public Person {
public:
    Admin(string n, string e, int pn, string uname, string pwd)
        : Person(n, e, pn, uname, pwd) {}

    void display() const override {
        cout << "Admin Name: " << name << ", Email: " << email << ", Phone: " << phonenumber << endl;
        cout << "Username: " << username << endl;
    }

    void addProduct(vector<Product>& productList, int id, string name, double price) {
        for(const auto& p : productList) {
            if (p.getId() == id) {
                cout << "Error: Product ID " << id << " already exists. Cannot add product.\n";
                return;
            }
        }
        productList.emplace_back(id, name, price);
        cout << "Product '" << name << "' added successfully.\n";
    }

    void addProduct(vector<Product>& productList, const Product& p) {
         for(const auto& prod : productList) {
            if (prod.getId() == p.getId()) {
                cout << "Error: Product ID " << p.getId() << " already exists. Cannot add product.\n";
                return;
            }
        }
        productList.push_back(p);
        cout << "Product '" << p.getName() << "' added successfully.\n";
    }

    string getRole() const override { return "admin"; }
};


// --- Login/Sign Up System Functions ---

void signUp() {
    string name, email, username, password;
    int phonenumber, roleChoiceNum;

    cout << "\n--- User Registration ---\n";
    
    // Clear buffer before getline if previous input might have left a newline
    // This is often needed if signUp is called after a cin >> operation.
    // For safety, adding it here.
    cin.clear(); // Clear potential error flags
    if(cin.peek() == '\n') { // Check if newline is the next char
        cin.ignore(1, '\n'); 
    }


    cout << "Enter name: ";
    getline(cin, name);

    cout << "Enter email: ";
    getline(cin, email);

    cout << "Enter phone number: ";
    while (!(cin >> phonenumber)) {
        cout << "Invalid phone number. Please enter digits only: ";
        cin.clear();
        cin.ignore(IGNORE_BUFFER_SIZE, '\n');
    }
    cin.ignore(IGNORE_BUFFER_SIZE, '\n');

    cout << "Enter username: ";
    getline(cin, username);

    for (const auto* user : userAccounts) {
        if (user->getUsername() == username) {
            cout << "Username already exists. Please try a different one.\n";
            return;
        }
    }

    cout << "Enter password: ";
    getline(cin, password);

    cout << "Register as (1 for Customer, 2 for Admin): ";
    cin >> roleChoiceNum;
     if (cin.fail()) {
        cin.clear();
        cin.ignore(IGNORE_BUFFER_SIZE, '\n');
        cout << "Invalid role choice. Registration failed.\n";
        return;
    }
    cin.ignore(IGNORE_BUFFER_SIZE, '\n');

    if (roleChoiceNum == 1) {
        userAccounts.push_back(new Customer(name, email, phonenumber, username, password));
        cout << "Customer account created successfully!\n";
    } else if (roleChoiceNum == 2) {
        userAccounts.push_back(new Admin(name, email, phonenumber, username, password));
        cout << "Admin account created successfully!\n";
    } else {
        cout << "Invalid role choice. Registration failed.\n";
    }
}

bool login() {
    string username, password;
    cout << "\n--- User Login ---\n";

    // Similar to signUp, ensure buffer is clean before getline
    cin.clear();
    if(cin.peek() == '\n') {
        cin.ignore(1, '\n');
    }

    cout << "Enter username: ";
    getline(cin, username);
    cout << "Enter password: ";
    getline(cin, password);

    for (Person* user : userAccounts) {
        if (user->getUsername() == username && user->checkPassword(password)) {
            currentLoggedInUser = user;
            cout << "Login successful. Welcome, " << currentLoggedInUser->getName() << "!\n";
            return true;
        }
    }
    cout << "Invalid username or password.\n";
    return false;
}

void logout() {
    if (currentLoggedInUser) {
        cout << "Logging out " << currentLoggedInUser->getName() << ".\n";
        currentLoggedInUser = nullptr;
    }
}

// Main Function with Menu
int main() {
    vector<Product> productList = {
        Product(1, "Smartphone", 299.99),
        Product(2, "Laptop", 799.49),
        Product(3, "Headphones", 49.99),
        Product(4, "T-Shirt", 19.99),
        Product(5, "Handbag", 120.00)
    };

    // For easier testing, you might want to pre-create an admin, or rely on signup.
    // userAccounts.push_back(new Admin("Admin Default", "admin@example.com", 111222333, "admin", "adminpass"));

    int mainChoice = -1; // Initialize to a value that allows loop entry
    do {
        if (!currentLoggedInUser) {
            cout << "\n====== Ali Express ======\n";
            cout << "1. Sign Up (Register)\n";
            cout << "2. Login\n";
            cout << "0. Exit System\n";
            cout << "Enter your choice: ";
            cin >> mainChoice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                cerr << "Error: Invalid input. Please enter a number." << endl;
                mainChoice = -1; 
                continue;
            }
            // No need for cin.ignore here if next action is not getline immediately
            // but if it were, then: cin.ignore(IGNORE_BUFFER_SIZE, '\n');

            switch (mainChoice) {
                case 1:
                    signUp();
                    break;
                case 2:
                    login();
                    break;
                case 0:
                    cout << "Exiting Daraz System. Thank you!\n";
                    break;
                default:
                    // If mainChoice was non-numeric, cin.fail() handles it.
                    // If it's numeric but out of range:
                    if (mainChoice != 0) { // Don't print for exit choice
                       cout << "Invalid choice. Please try again.\n";
                    }
            }
        } else { // Logged In
            cout << "\n====== Daraz System Menu (Logged in as: " << currentLoggedInUser->getName() << " - " << currentLoggedInUser->getRole() << ") ======\n";
            cout << "1. View Products\n";
            cout << "2. Display My Info\n";

            if (currentLoggedInUser->getRole() == "customer") {
                cout << "3. Add to Cart\n";
                cout << "4. View Cart\n";
                cout << "5. Checkout\n";
            } else if (currentLoggedInUser->getRole() == "admin") {
                cout << "3. Admin - Add Product\n";
                cout << "4. View All Users (Admin only)\n";
            }
            cout << "9. Logout\n";
            cout << "0. Exit System\n";
            cout << "Enter your choice: ";
            
            int loggedInChoice; // Use a different variable for the inner menu
            cin >> loggedInChoice;

            if (cin.fail()) {
                cin.clear();
                cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                cerr << "Error: Invalid input. Please enter a number." << endl;
                // mainChoice is used for the outer loop condition, don't change it here to 0 unless exiting
                // Keep the user in the logged-in menu by continuing the loop
                continue; 
            }
            // No need for cin.ignore here if next action is not getline immediately

            try {
                switch (loggedInChoice) {
                    case 1:
                        cout << "\n--- Product List ---\n";
                        if (productList.empty()){
                            cout << "No products available at the moment.\n";
                        } else {
                            for (const auto& product : productList) {
                                product.display();
                            }
                        }
                        cout << "--------------------\n";
                        break;
                    case 2:
                        currentLoggedInUser->display();
                        break;
                    case 3:
                        if (currentLoggedInUser->getRole() == "customer") {
                            Customer* customer = dynamic_cast<Customer*>(currentLoggedInUser);
                            if (customer) {
                                int pid;
                                cout << "Enter Product ID to add to cart: ";
                                cin >> pid;
                                if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                                    throw "Invalid input. Please enter a valid Product ID.";
                                }
                                // cin.ignore after pid input
                                cin.ignore(IGNORE_BUFFER_SIZE, '\n'); 

                                bool found = false;
                                for (const auto& product : productList) {
                                    if (product.getId() == pid) {
                                        customer->addToCart(product);
                                        found = true;
                                        break;
                                    }
                                }
                                if (!found) cout << "Product not found.\n";
                            }
                        } else if (currentLoggedInUser->getRole() == "admin") {
                            Admin* admin = dynamic_cast<Admin*>(currentLoggedInUser);
                            if (admin) {
                                int pid;
                                string pname;
                                double price;
                                cout << "Enter new product ID: ";
                                cin >> pid;
                                if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                                    throw "Invalid input. Please enter a valid Product ID.";
                                }
                                cin.ignore(IGNORE_BUFFER_SIZE, '\n'); 
                                cout << "Enter product name: ";
                                getline(cin, pname);
                                cout << "Enter product price: ";
                                cin >> price;
                                if (cin.fail()) {
                                    cin.clear();
                                    cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                                    throw "Invalid input. Please enter a valid price.";
                                }
                                cin.ignore(IGNORE_BUFFER_SIZE, '\n');
                                admin->addProduct(productList, pid, pname, price);
                            }
                        }
                        break;
                    case 4:
                        if (currentLoggedInUser->getRole() == "customer") {
                            Customer* customer = dynamic_cast<Customer*>(currentLoggedInUser);
                            if (customer) customer->viewCart();
                        } else if (currentLoggedInUser->getRole() == "admin") {
                            cout << "\n--- Registered Users ---\n";
                            if (userAccounts.empty()) {
                                cout << "No users registered yet.\n";
                            } else {
                                for (const auto* user : userAccounts) {
                                    user->display();
                                    cout << "------------------------\n";
                                }
                            }
                        }
                        break;
                    case 5:
                        if (currentLoggedInUser->getRole() == "customer") {
                            Customer* customer = dynamic_cast<Customer*>(currentLoggedInUser);
                            if (customer) customer->checkout();
                        } else {
                             cout << "Invalid choice for Admin. Please try again.\n";
                        }
                        break;
                    case 9:
                        logout();
                        mainChoice = -1; // To ensure the outer loop continues and shows login menu
                        break;
                    case 0:
                        cout << "Exiting Daraz System. Thank you!\n";
                        mainChoice = 0; // Set outer loop condition to exit
                        break;
                    default:
                        cout << "Invalid choice. Please try again.\n";
                }
            } catch (const char* e) {
                cerr << "Error: " << e << endl;
            } catch (const std::exception& e) {
                cerr << "An unexpected error occurred: " << e.what() << endl;
            }
            // If user logged out or exited, mainChoice will be 0 or -1, handling the loop.
            // Otherwise, the inner menu (logged-in state) continues.
            if (loggedInChoice == 0 && currentLoggedInUser) { // If exited from inner menu
                mainChoice = 0; // Propagate exit to outer loop
            } else if (loggedInChoice == 9) { // If logged out
                 mainChoice = -1; // Will show login menu
            }


        }
    } while (mainChoice != 0);

    // Cleanup dynamically allocated users
    for (Person* user : userAccounts) {
        delete user;
    }
    userAccounts.clear();

    return 0;
}
