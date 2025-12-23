#include <iostream>
#include <string>
#include <cstdlib>   // for system("cls")
#include <iomanip>   // for setw, setprecision
#include <cctype>    // for tolower
using namespace std;

/* ==========================================================
   CONSTANTS (Limits)
   ========================================================== */
const int MAX_PRODUCTS = 50;
const int MAX_CAT_CHILDREN = 20;
const int MAX_ORDER_ITEMS = 50;

/* ==========================================================
   SCREEN HELPERS
   ========================================================== */
void clearScreen() {
#ifdef _WIN32
    system("cls");
#else
    system("clear");
#endif
}

void waitForEnter() {
    cout << "\n\nPress Enter to continue...";
    cin.ignore(999, '\n');
}

/* ==========================================================
   STRING HELPER (for case-insensitive search)
   ========================================================== */
string toLower(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); ++i) {
        r[i] = static_cast<char>(tolower(static_cast<unsigned char>(r[i])));
    }
    return r;
}

/* ==========================================================
   PRODUCT
   ========================================================== */
class Product {
public:
    int id;
    string name;
    double price;
    string category;
    int stock;     // stock per product
};

/* ==========================================================
   CATALOG (static array)
   ========================================================== */
class Catalog {
private:
    Product products[MAX_PRODUCTS];
    int count;
    int nextId;

public:
    Catalog() {
        count = 0;
        nextId = 1;
    }

    void seed() {
        /* ============================
           ELECTRONICS (5)
           ============================ */
        addProduct("iPhone 15",       799.0,  "Electronics", 8);
        addProduct("Google Pixel 7",  449.0,  "Electronics", 7);
        addProduct("Samsung S23",     699.0,  "Electronics", 6);
        addProduct("MacBook Air M1",  599.0,  "Electronics", 5);
        addProduct("Sony WH-1000XM4", 149.0,  "Electronics",10);

        /* ============================
           FASHION (5)
           ============================ */
        addProduct("Blue T-Shirt",   9.99,  "Fashion", 20);
        addProduct("Black Hoodie",   19.99, "Fashion", 15);
        addProduct("Denim Jacket",   49.99, "Fashion", 9);
        addProduct("Sneakers",       49.99, "Fashion", 12);
        addProduct("Formal Shirt",   29.99, "Fashion", 18);

        /* ============================
           HOME (5)
           ============================ */
        addProduct("Air Fryer",         99.99, "Home", 10);
        addProduct("Lamp",              29.99, "Home", 14);
        addProduct("Soft Cushion Set",  24.99, "Home", 25);
        addProduct("Kitchen Blender",   69.99, "Home", 11);
        addProduct("Flower Vase",       14.99, "Home", 30);
    }

    void addProduct(const string& name, double price, const string& cat, int stock) {
        if (count >= MAX_PRODUCTS) {
            cout << "Catalog full.\n";
            return;
        }
        products[count].id = nextId++;
        products[count].name = name;
        products[count].price = price;
        products[count].category = cat;
        products[count].stock = stock;
        count++;
    }

    void printHeader() const {
        cout << "\n"
             << left << setw(4)  << "ID"   << "  "
             << left << setw(22) << "Name"
             << left << setw(14) << "Category"
             << left << setw(12) << "Price"
             << "Stock\n";
        cout << "---------------------------------------------------------------\n";
    }

    void showAll() const {
        cout << "\nPRODUCT LIST:\n";
        if (count == 0) {
            cout << "No products.\n";
            return;
        }

        printHeader();

        for (int i = 0; i < count; i++) {
            cout << left << setw(4)  << products[i].id << "  "
                 << left << setw(22) << products[i].name
                 << left << setw(14) << products[i].category;

            // Price column: $ + 2 decimal
            cout << left << setw(1) << "$"
                 << left << setw(11) << fixed << setprecision(2) << products[i].price;

            // Stock
            cout << products[i].stock << "\n";
        }
    }

    Product* findById(int id) {
        for (int i = 0; i < count; i++)
            if (products[i].id == id)
                return &products[i];
        return NULL;
    }

    // ==== UPDATED: case-insensitive, partial search by name ====
    void searchByName(const string& key) const {
        cout << "\nSearch by name: " << key << "\n";

        string keyLower = toLower(key);
        if (keyLower.empty()) {
            cout << "No products found.\n";
            return;
        }

        bool found = false;

        // First pass: check if any product matches (case-insensitive, partial)
        for (int i = 0; i < count; i++) {
            string nameLower = toLower(products[i].name);
            if (nameLower.find(keyLower) != string::npos) {
                found = true;
                break;
            }
        }

        if (!found) {
            cout << "No products found.\n";
            return;
        }

        printHeader();

        // Second pass: print all matches
        for (int i = 0; i < count; i++) {
            string nameLower = toLower(products[i].name);
            if (nameLower.find(keyLower) != string::npos) {
                cout << left << setw(4)  << products[i].id << "  "
                     << left << setw(22) << products[i].name
                     << left << setw(14) << products[i].category
                     << left << setw(1)  << "$"
                     << left << setw(11) << fixed << setprecision(2) << products[i].price
                     << products[i].stock << "\n";
            }
        }
    }

    // Category search: exact match, jaise tum chahte ho
    void searchByCategory(const string& cat) const {
        bool found = false;
        cout << "\nSearch by category: " << cat << "\n";

        for (int i = 0; i < count; i++) {
            if (products[i].category == cat) {
                found = true;
                break;
            }
        }
        if (!found) {
            cout << "No products found.\n";
            return;
        }

        printHeader();

        for (int i = 0; i < count; i++) {
            if (products[i].category == cat) {
                cout << left << setw(4)  << products[i].id << "  "
                     << left << setw(22) << products[i].name
                     << left << setw(14) << products[i].category
                     << left << setw(1)  << "$"
                     << left << setw(11) << fixed << setprecision(2) << products[i].price
                     << products[i].stock << "\n";
            }
        }
    }

    int getStock(int pid) const {
        for (int i = 0; i < count; i++) {
            if (products[i].id == pid) return products[i].stock;
        }
        return 0;
    }

    bool reduceStock(int pid, int qty) {
        for (int i = 0; i < count; i++) {
            if (products[i].id == pid) {
                if (products[i].stock < qty) return false;
                products[i].stock -= qty;
                return true;
            }
        }
        return false;
    }
};

/* ==========================================================
   CART (Linked List)
   ========================================================== */
struct CartNode {
    Product product;
    int qty;
    CartNode* next;
};

class Cart {
private:
    CartNode* head;

public:
    Cart() { head = NULL; }

    ~Cart() { clear(); }

    bool isEmpty() const { return head == NULL; }

    CartNode* getHead() const { return head; }

    // total qty of a product currently in cart
    int getQtyForProduct(int pid) const {
        int total = 0;
        CartNode* temp = head;
        while (temp) {
            if (temp->product.id == pid) total += temp->qty;
            temp = temp->next;
        }
        return total;
    }

    void addItem(const Product& p, int qty) {
        CartNode* temp = head;
        while (temp) {
            if (temp->product.id == p.id) {
                temp->qty += qty;
                return;
            }
            temp = temp->next;
        }

        CartNode* node = new CartNode;
        node->product = p;
        node->qty = qty;
        node->next = head;
        head = node;
    }

    bool removeItem(int pid, int qty, Product& removedProd, int& removedQty) {
        CartNode* prev = NULL;
        CartNode* cur = head;

        while (cur) {
            if (cur->product.id == pid) {
                removedProd = cur->product;

                if (qty <= 0 || qty >= cur->qty) {
                    removedQty = cur->qty;

                    if (prev == NULL)
                        head = cur->next;
                    else
                        prev->next = cur->next;

                    delete cur;
                }
                else {
                    cur->qty -= qty;
                    removedQty = qty;
                }
                return true;
            }
            prev = cur;
            cur = cur->next;
        }
        return false;
    }

    void showCart() const {
        if (!head) {
            cout << "Cart is empty.\n";
            return;
        }
        CartNode* temp = head;
        double total = 0;

        cout << "\nCART ITEMS:\n";
        while (temp) {
            double line = temp->product.price * temp->qty;
            cout << "ID: " << temp->product.id
                 << "  " << temp->product.name
                 << "  Qty: " << temp->qty
                 << "  Price: $" << fixed << setprecision(2) << temp->product.price
                 << "  Total: $" << fixed << setprecision(2) << line << "\n";
            total += line;
            temp = temp->next;
        }
        cout << "Cart Total: $" << fixed << setprecision(2) << total << "\n";
    }

    void clear() {
        while (head) {
            CartNode* next = head->next;
            delete head;
            head = next;
        }
    }

    double totalPrice() const {
        double total = 0;
        CartNode* temp = head;
        while (temp) {
            total += temp->product.price * temp->qty;
            temp = temp->next;
        }
        return total;
    }
};

/* ==========================================================
   STACK (Undo)
   ========================================================== */
enum ActionType { ACT_ADD, ACT_REMOVE };

struct Action {
    ActionType type;
    Product productSnapshot;
    int qty;
};

class UndoStack {
private:
    Action data[100];
    int top;

public:
    UndoStack() { top = -1; }

    void pushAdd(const Product& p, int qty) {
        if (top >= 99) return;
        top++;
        data[top].type = ACT_ADD;
        data[top].productSnapshot = p;
        data[top].qty = qty;
    }

    void pushRemove(const Product& p, int qty) {
        if (top >= 99) return;
        top++;
        data[top].type = ACT_REMOVE;
        data[top].productSnapshot = p;
        data[top].qty = qty;
    }

    bool undo(Cart& cart) {
        if (top < 0) return false;

        Action act = data[top--];
        Product dummy;
        int x;

        if (act.type == ACT_ADD)
            cart.removeItem(act.productSnapshot.id, act.qty, dummy, x);
        else
            cart.addItem(act.productSnapshot, act.qty);

        return true;
    }

    void clear() { top = -1; }
};

/* ==========================================================
   ORDER QUEUE
   ========================================================== */
struct OrderItem {
    Product product;
    int qty;
};

struct Order {
    int id;
    OrderItem items[MAX_ORDER_ITEMS];
    int itemCount;
    double total;
};

class OrderQueue {
private:
    Order data[50];
    int frontIndex, rearIndex, count, nextId;

public:
    OrderQueue() {
        frontIndex = 0;
        rearIndex = 0;
        count = 0;
        nextId = 1;
    }

    bool enqueue(const Order& o) {
        if (count >= 50) return false;

        data[rearIndex] = o;
        rearIndex = (rearIndex + 1) % 50;
        count++;
        return true;
    }

    bool dequeue(Order& o) {
        if (count <= 0) return false;

        o = data[frontIndex];
        frontIndex = (frontIndex + 1) % 50;
        count--;
        return true;
    }

    int newId() { return nextId++; }

    void showOrders() const {
        if (count == 0) {
            cout << "No pending orders.\n";
            return;
        }

        int idx = frontIndex;
        cout << "\nPENDING ORDERS:\n";
        for (int i = 0; i < count; i++) {
            cout << "Order #" << data[idx].id
                 << "  Total: $" << fixed << setprecision(2) << data[idx].total << "\n";
            for (int j = 0; j < data[idx].itemCount; j++) {
                cout << "   ID: " << data[idx].items[j].product.id
                     << "  " << data[idx].items[j].product.name
                     << "  Qty: " << data[idx].items[j].qty
                     << "  Price: $" << fixed << setprecision(2)
                     << data[idx].items[j].product.price << "\n";
            }
            idx = (idx + 1) % 50;
        }
    }
};

/* ==========================================================
   CATEGORY TREE
   ========================================================== */
class CategoryTree {
private:
    struct CatNode {
        string name;
        CatNode* children[MAX_CAT_CHILDREN];
        int childCount;

        CatNode(const string& n) : name(n), childCount(0) {
            for (int i = 0; i < MAX_CAT_CHILDREN; i++)
                children[i] = NULL;
        }
    };

    CatNode* root;

    void print(CatNode* n, int level) const {
        if (!n) return;

        for (int i = 0; i < level; i++) cout << "  ";
        cout << "- " << n->name << "\n";

        for (int i = 0; i < n->childCount; i++)
            print(n->children[i], level + 1);
    }

    CatNode* find(CatNode* n, const string& name) {
        if (!n) return NULL;
        if (n->name == name) return n;

        for (int i = 0; i < n->childCount; i++) {
            CatNode* found = find(n->children[i], name);
            if (found) return found;
        }
        return NULL;
    }

public:
    CategoryTree() {
        root = new CatNode("All");
    }

    void addCategory(const string& parent, const string& child) {
        CatNode* p = find(root, parent);
        if (!p) {
            cout << "Parent not found.\n";
            return;
        }
        if (p->childCount >= MAX_CAT_CHILDREN) {
            cout << "Category full.\n";
            return;
        }

        p->children[p->childCount++] = new CatNode(child);
    }

    void showTree() const { print(root, 0); }
};

/* ==========================================================
   INPUT HELPERS
   ========================================================== */
int readInt(const string& msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        cin.clear();
        cin.ignore(999, '\n');
        cout << "Try again: ";
    }
    cin.ignore(999, '\n');
    return x;
}

string readLine(const string& msg) {
    cout << msg;
    string s;
    getline(cin, s);
    return s;
}

/* ==========================================================
   MENUS
   ========================================================== */
void cartMenu(Catalog& cat, Cart& cart, UndoStack& undo) {
    int ch = -1;

    while (ch != 0) {
        clearScreen();
        cout << "\n--- CART MENU ---\n";
        cout << "1. Show cart\n";
        cout << "2. Add item\n";
        cout << "3. Remove item\n";
        cout << "4. Undo last action\n";
        cout << "0. Back to main menu\n";
        ch = readInt("Choose: ");

        if (ch == 1) {
            clearScreen();
            cart.showCart();
            waitForEnter();
        }
        else if (ch == 2) {
            clearScreen();
            cat.showAll();
            int id = readInt("\nEnter product ID to add: ");
            int q = readInt("Qty: ");
            if (q <= 0) {
                cout << "Quantity must be positive.\n";
                waitForEnter();
                continue;
            }
            Product* p = cat.findById(id);
            if (p) {
                int already = cart.getQtyForProduct(p->id);
                int available = p->stock - already;
                if (available <= 0) {
                    cout << "\nNo stock left for this product.\n";
                } else if (q > available) {
                    cout << "\nYou can only add " << available
                         << " more unit(s) for this product.\n";
                } else {
                    cart.addItem(*p, q);
                    undo.pushAdd(*p, q);
                    cout << "\nItem added to cart.\n";
                }
            }
            else {
                cout << "Invalid product ID.\n";
            }
            waitForEnter();
        }
        else if (ch == 3) {
            clearScreen();
            cart.showCart();
            int id = readInt("\nEnter ID to remove: ");
            int q = readInt("Qty (0 = remove all): ");

            Product rp;
            int rq;
            if (cart.removeItem(id, q, rp, rq)) {
                undo.pushRemove(rp, rq);
                cout << "\nItem removed from cart.\n";
            } else {
                cout << "Not found in cart.\n";
            }
            waitForEnter();
        }
        else if (ch == 4) {
            clearScreen();
            if (!undo.undo(cart)) cout << "Nothing to undo.\n";
            else cout << "Last action undone.\n";
            waitForEnter();
        }
    }
}

void orderMenu(Catalog& cat, Cart& cart, UndoStack& undo, OrderQueue& oq) {
    int ch = -1;

    while (ch != 0) {
        clearScreen();
        cout << "\n--- ORDERS MENU ---\n";
        cout << "1. View pending orders\n";
        cout << "2. Place order from cart\n";
        cout << "3. Process next order\n";
        cout << "0. Back to main menu\n";

        ch = readInt("Choose: ");

        if (ch == 1) {
            clearScreen();
            oq.showOrders();
            waitForEnter();
        }
        else if (ch == 2) {
            clearScreen();
            if (cart.isEmpty()) {
                cout << "Cart is empty, cannot place order.\n";
                waitForEnter();
                continue;
            }

            Order o;
            o.id = oq.newId();
            o.itemCount = 0;
            o.total = 0;

            CartNode* temp;
            temp = cart.getHead();
            while (temp) {
                if (o.itemCount < MAX_ORDER_ITEMS) {
                    o.items[o.itemCount].product = temp->product;
                    o.items[o.itemCount].qty = temp->qty;
                    o.total += temp->product.price * temp->qty;
                    o.itemCount++;
                }
                temp = temp->next;
            }

            // Check stock again for safety
            bool stockOk = true;
            for (int i = 0; i < o.itemCount; i++) {
                int pid = o.items[i].product.id;
                int qty = o.items[i].qty;
                if (cat.getStock(pid) < qty) {
                    stockOk = false;
                    break;
                }
            }

            if (!stockOk) {
                cout << "Error: Not enough stock to place this order.\n";
            } else {
                // Reduce stock in catalog
                for (int i = 0; i < o.itemCount; i++) {
                    int pid = o.items[i].product.id;
                    int qty = o.items[i].qty;
                    cat.reduceStock(pid, qty);
                }

                if (oq.enqueue(o)) {
                    cout << "Order placed. ID: " << o.id
                         << "  Total: $" << fixed << setprecision(2) << o.total << "\n";
                    cart.clear();
                    undo.clear();
                } else {
                    cout << "Order queue is full.\n";
                }
            }

            waitForEnter();
        }
        else if (ch == 3) {
            clearScreen();
            Order o;
            if (oq.dequeue(o)) {
                cout << "Processed order #" << o.id
                     << "  Total: $" << fixed << setprecision(2) << o.total << "\n";
            } else {
                cout << "No pending orders.\n";
            }
            waitForEnter();
        }
    }
}

void categoryMenu(CategoryTree& ct) {
    int ch = -1;
    while (ch != 0) {
        clearScreen();
        cout << "\n--- CATEGORY MENU ---\n";
        cout << "1. Show category tree\n";
        cout << "2. Add category\n";
        cout << "0. Back to main menu\n";
        ch = readInt("Choose: ");

        if (ch == 1) {
            clearScreen();
            ct.showTree();
            waitForEnter();
        }
        else if (ch == 2) {
            clearScreen();
            string p = readLine("Parent category name: ");
            string c = readLine("Child category name: ");
            ct.addCategory(p, c);
            cout << "\n(if no error above, category was added.)\n";
            waitForEnter();
        }
    }
}

void searchMenu(Catalog& cat) {
    int ch = -1;
    while (ch != 0) {
        clearScreen();
        cout << "\n--- SEARCH MENU ---\n";
        cout << "1. Search by name\n";
        cout << "2. Search by category\n";
        cout << "0. Back to main menu\n";
        ch = readInt("Choose: ");

        if (ch == 1) {
            clearScreen();
            string key = readLine("Enter name to search: ");
            cat.searchByName(key);
            waitForEnter();
        }
        else if (ch == 2) {
            clearScreen();
            string catg = readLine("Enter category to search: ");
            cat.searchByCategory(catg);
            waitForEnter();
        }
    }
}

/* ==========================================================
   MAIN
   ========================================================== */
int main() {
    Catalog catalog;
    Cart cart;
    UndoStack undo;
    OrderQueue orders;
    CategoryTree tree;

    catalog.seed();
    tree.addCategory("All", "Electronics");
    tree.addCategory("All", "Fashion");
    tree.addCategory("All", "Home");

    int ch = -1;

    while (ch != 0) {
        clearScreen();
        cout << "===== SIMPLE E-COMMERCE SYSTEM =====\n";
        cout << "1. View products\n";
        cout << "2. Cart\n";
        cout << "3. Orders\n";
        cout << "4. Categories\n";
        cout << "5. Search\n";
        cout << "0. Exit\n";
        ch = readInt("Choose: ");

        if (ch == 1) {
            clearScreen();
            catalog.showAll();
            waitForEnter();
        }
        else if (ch == 2) {
            cartMenu(catalog, cart, undo);
        }
        else if (ch == 3) {
            orderMenu(catalog, cart, undo, orders);
        }
        else if (ch == 4) {
            categoryMenu(tree);
        }
        else if (ch == 5) {
            searchMenu(catalog);
        }
    }

    return 0;
}
