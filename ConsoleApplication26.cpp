#include <iostream>
#include <string>
#include <cctype>
#include <cstdlib>
using namespace std;

string toLowerStr(string s) {
    for (size_t i = 0; i < s.size(); i++) s[i] = tolower(s[i]);
    return s;
}

const int QUEUE_SIZE = 5;
const int STACK_SIZE = 100;

struct Product {
    int    id;
    string name;
    double price;
    int    stock;
};

struct ProductNode {
    Product      data;
    ProductNode* next;
    ProductNode(Product p) : data(p), next(NULL) {}
};

class ProductList {
private:
    ProductNode* head;

public:
    ProductList() : head(NULL) {}

    ~ProductList() {
        while (head != NULL) {
            ProductNode* temp = head;
            head = head->next;
            delete temp;
        }
    }

    bool isEmpty() const { return head == NULL; }

    void insert(Product p) {
        ProductNode* newNode = new ProductNode(p);
        if (head == NULL) {
            head = newNode;
            return;
        }
        ProductNode* temp = head;
        while (temp->next != NULL)
            temp = temp->next;
        temp->next = newNode;
    }

    Product* search(int id) const {
        ProductNode* current = head;
        while (current != NULL) {
            if (current->data.id == id) return &(current->data);
            current = current->next;
        }
        return NULL;
    }

    Product* searchByName(const string& name) const {
        ProductNode* current = head;
        while (current != NULL) {
            if (toLowerStr(current->data.name) == toLowerStr(name))
                return &(current->data);
            current = current->next;
        }
        return NULL;
    }

    bool remove(int id) {
        if (head == NULL) return false;

        if (head->data.id == id) {
            ProductNode* temp = head;
            head = head->next;
            delete temp;
            return true;
        }

        ProductNode* temp = head;
        while (temp->next != NULL && temp->next->data.id != id)
            temp = temp->next;
        if (temp->next == NULL) return false;

        ProductNode* del = temp->next;
        temp->next = del->next;
        delete del;
        return true;
    }

    void display() const {
        if (head == NULL) {
            cout << "Catalog is empty.\n";
            return;
        }
        ProductNode* temp = head;
        while (temp != NULL) {
            cout << "[ID: " << temp->data.id << "] " << temp->data.name
                << " | Price: " << temp->data.price
                << " | Stock: " << temp->data.stock << endl;
            temp = temp->next;
        }
    }
};

struct Order {
    int    orderID;
    string customer;
    int    productID;
    int    quantity;
    string status;

    Order(int id, string c, int p, int q)
        : orderID(id), customer(c), productID(p), quantity(q), status("Pending") {
    }
};

void printOrder(const Order& o) {
    cout << "Order #" << o.orderID << " | Customer: " << o.customer
        << " | Product ID: " << o.productID << " | Qty: " << o.quantity
        << " | Status: " << o.status << endl;
}

struct Node {
    Order data;
    Node* left, * right;
    Node(Order o) : data(o), left(NULL), right(NULL) {}
};

class OrderBST {
private:
    Node* root;

    Node* insertNode(Node* node, Order o) {
        if (node == NULL)
            return new Node(o);
        if (o.orderID < node->data.orderID)
            node->left = insertNode(node->left, o);
        else
            node->right = insertNode(node->right, o);
        return node;
    }

    Node* searchNode(Node* node, int id) const {
        if (node == NULL) return NULL;
        if (node->data.orderID == id) return node;
        if (id > node->data.orderID)
            return searchNode(node->right, id);
        return searchNode(node->left, id);
    }

    Node* getSuccessor(Node* curr) {
        curr = curr->right;
        while (curr != NULL && curr->left != NULL)
            curr = curr->left;
        return curr;
    }

    Node* delNode(Node* node, int id) {
        if (node == NULL) return node;

        if (node->data.orderID > id)
            node->left = delNode(node->left, id);
        else if (node->data.orderID < id)
            node->right = delNode(node->right, id);
        else {

            if (node->left == NULL) {
                Node* temp = node->right;
                delete node;
                return temp;
            }
            if (node->right == NULL) {
                Node* temp = node->left;
                delete node;
                return temp;
            }

            Node* succ = getSuccessor(node);
            node->data = succ->data;
            node->right = delNode(node->right, succ->data.orderID);
        }
        return node;
    }

    void inorderTraversal(Node* node) const {
        if (node == NULL) return;
        inorderTraversal(node->left);
        printOrder(node->data);
        inorderTraversal(node->right);
    }
    void preorderTraversal(Node* node) const {
        if (node == NULL) return;
        printOrder(node->data);
        preorderTraversal(node->left);
        preorderTraversal(node->right);
    }
    void postorderTraversal(Node* node) const {
        if (node == NULL) return;
        postorderTraversal(node->left);
        postorderTraversal(node->right);
        printOrder(node->data);
    }

    void destroy(Node* node) {
        if (node == NULL) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    OrderBST() : root(NULL) {}
    ~OrderBST() { destroy(root); }

    bool insert(Order o) {
        if (searchNode(root, o.orderID) != NULL) return false;
        root = insertNode(root, o);
        return true;
    }

    Order* search(int id) const {
        Node* n = searchNode(root, id);
        return (n == NULL) ? NULL : &(n->data);
    }

    bool remove(int id) {
        if (searchNode(root, id) == NULL) return false;
        root = delNode(root, id);
        return true;
    }

    void displayInorder() const {
        if (root == NULL) cout << "No orders.\n";
        else inorderTraversal(root);
    }
    void displayPreorder() const {
        if (root == NULL) cout << "No orders.\n";
        else preorderTraversal(root);
    }
    void displayPostorder() const {
        if (root == NULL) cout << "No orders.\n";
        else postorderTraversal(root);
    }
};

class OrderQueue {
private:
    int queueArr[QUEUE_SIZE];
    int front, rear;

public:
    OrderQueue() : front(-1), rear(-1) {}

    bool isEmpty() const { return front == -1; }
    bool isFull()  const { return (rear + 1) % QUEUE_SIZE == front; }

    int size() const {
        if (isEmpty()) return 0;
        return (rear - front + QUEUE_SIZE) % QUEUE_SIZE + 1;
    }

    bool enqueue(int id) {
        if (isFull()) return false;
        if (isEmpty()) front = rear = 0;
        else rear = (rear + 1) % QUEUE_SIZE;
        queueArr[rear] = id;
        return true;
    }

    bool dequeue(int& id) {
        if (isEmpty()) return false;
        id = queueArr[front];
        if (front == rear) front = rear = -1;
        else front = (front + 1) % QUEUE_SIZE;
        return true;
    }

    int peek() const {
        if (isEmpty()) return -1;
        return queueArr[front];
    }

    int getRear() const {
        if (isEmpty()) return -1;
        return queueArr[rear];
    }

    int idAt(int pos) const {
        return queueArr[(front + pos) % QUEUE_SIZE];
    }

    bool insertFront(int id) {
        if (isFull()) return false;
        if (isEmpty()) front = rear = 0;
        else front = (front - 1 + QUEUE_SIZE) % QUEUE_SIZE;
        queueArr[front] = id;
        return true;
    }

    bool deleteRear(int& id) {
        if (isEmpty()) return false;
        id = queueArr[rear];
        if (front == rear) front = rear = -1;
        else rear = (rear - 1 + QUEUE_SIZE) % QUEUE_SIZE;
        return true;
    }
};

enum ActionType { CREATE_ORDER = 1, UPDATE_STATUS };

struct Action {
    ActionType type;
    int        orderId;
};

string actionName(ActionType t) {
    if (t == CREATE_ORDER) return "CREATE_ORDER";
    return "UPDATE_STATUS";
}

class ActionStack {
private:
    Action data[STACK_SIZE];
    int    topIndex;

public:
    ActionStack() : topIndex(-1) {}

    bool isEmpty() const { return topIndex == -1; }
    bool isFull()  const { return topIndex == STACK_SIZE - 1; }
    int  size()    const { return topIndex + 1; }

    bool push(Action a) {
        if (isFull()) return false;
        topIndex++;
        data[topIndex] = a;
        return true;
    }

    bool pop(Action& a) {
        if (isEmpty()) return false;
        a = data[topIndex];
        topIndex--;
        return true;
    }

    bool top(Action& a) const {
        if (isEmpty()) return false;
        a = data[topIndex];
        return true;
    }

    void display() const {
        if (isEmpty()) {
            cout << "Stack is empty.\n";
            return;
        }
        cout << "Stack elements (top to bottom):\n";
        for (int i = topIndex; i >= 0; i--)
            cout << actionName(data[i].type) << " - order #" << data[i].orderId << endl;
    }
};

ProductList catalog;
OrderBST    orders;
OrderQueue  waiting;
ActionStack history;
int         nextOrderID = 1001;  // auto-generated, unique per order

int readInt(const string& msg) {
    int x;
    cout << msg;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter a number: ";
    }
    return x;
}

double readDouble(const string& msg) {
    double x;
    cout << msg;
    while (!(cin >> x)) {
        if (cin.eof()) return 0;
        cin.clear();
        cin.ignore(1000, '\n');
        cout << "Invalid input. Enter a number: ";
    }
    return x;
}

// Preloaded products so the customer sees a ready catalog
void seedCatalog() {
    Product items[] = {
        { 101, "Laptop",   15000, 10 },
        { 102, "Phone",     8000, 15 },
        { 103, "Headset",    500, 30 },
        { 104, "Keyboard",   350, 20 },
        { 105, "Mouse",      200, 25 }
    };
    for (int i = 0; i < 5; i++) catalog.insert(items[i]);
}

// Accepts either a numeric ID or a product name
Product* findProductByInput(const string& input) {
    bool allDigits = !input.empty() && input.size() <= 9;
    for (size_t i = 0; i < input.size(); i++)
        if (!isdigit(input[i])) { allDigits = false; break; }

    if (allDigits) return catalog.search(atoi(input.c_str()));
    return catalog.searchByName(input);
}

void insertProduct() {
    Product p;
    p.id = readInt("Product ID: ");
    if (p.id <= 0) { cout << "ID must be a positive number.\n"; return; }
    if (catalog.search(p.id) != NULL) { cout << "Duplicate ID. Product not added.\n"; return; }
    cout << "Name (one word): ";
    cin >> p.name;
    p.price = readDouble("Price: ");
    p.stock = readInt("Stock: ");
    if (p.price < 0 || p.stock < 0) { cout << "Price and stock cannot be negative.\n"; return; }
    catalog.insert(p);
    cout << "Product added.\n";
}

void deleteProduct() {
    int id = readInt("Product ID to delete: ");
    if (catalog.remove(id)) cout << "Product deleted.\n";
    else                    cout << "Product not found.\n";
}

void searchProduct() {
    string input;
    cout << "Enter product ID or name: ";
    cin >> input;
    Product* p = findProductByInput(input);
    if (p == NULL) {
        cout << "Product not found.\n";
        return;
    }
    cout << "[ID: " << p->id << "] " << p->name
        << " | Price: " << p->price << " | Stock: " << p->stock << endl;
}

void placeOrder() {
    if (catalog.isEmpty()) { cout << "Catalog is empty. No products available.\n"; return; }
    if (waiting.isFull()) { cout << "Queue is Full (Overflow)\n"; return; }
    if (history.isFull()) { cout << "Stack Overflow! Undo history is full.\n"; return; }

    // Step 1: the customer sees the available products first
    cout << "\n--- Available Products ---\n";
    catalog.display();

    // Step 2: he decides whether to add a product (0 = cancel)
    string input;
    cout << "Enter product ID or name to add (0 to cancel): ";
    cin >> input;
    if (input == "0") { cout << "Cancelled.\n"; return; }

    Product* p = findProductByInput(input);
    if (p == NULL) { cout << "Product not found.\n"; return; }
    cout << "Selected: " << p->name << " (stock: " << p->stock << ")\n";
    int productID = p->id;

    int qty = readInt("Quantity: ");
    if (qty <= 0 || qty > p->stock) {
        cout << "Invalid quantity (stock available: " << p->stock << ").\n";
        return;
    }

    // Step 3: order details (the order ID is generated automatically)
    int id = nextOrderID;

    string customer;
    cout << "Customer name (one word): ";
    cin >> customer;

    p->stock -= qty;
    orders.insert(Order(id, customer, productID, qty));
    waiting.enqueue(id);
    Action a = { CREATE_ORDER, id };
    history.push(a);
    nextOrderID++;
    cout << "Order placed. Your Order ID is #" << id
        << " | Waiting orders: " << waiting.size() << endl;
}

void fulfillNext() {
    if (waiting.isEmpty()) { cout << "Queue is Empty (Underflow)\n"; return; }
    if (history.isFull()) { cout << "Stack Overflow! Undo history is full.\n"; return; }

    int id;
    waiting.dequeue(id);
    Order* o = orders.search(id);
    if (o == NULL) return;
    o->status = "Shipped";
    Action a = { UPDATE_STATUS, id };
    history.push(a);
    cout << "Fulfilled: ";
    printOrder(*o);
}

void searchOrder() {
    int id = readInt("Order ID: ");
    Order* o = orders.search(id);
    if (o == NULL) cout << "Order not found.\n";
    else           printOrder(*o);
}

// Remove one order ID from the queue, keeping the others in the same order
void removeFromQueue(int id) {
    int n = waiting.size();
    for (int i = 0; i < n; i++) {
        int x;
        waiting.dequeue(x);
        if (x != id) waiting.enqueue(x);
    }
}

// Remove every history entry of an order from the stack, keeping the others in the same order
void removeFromHistory(int id) {
    ActionStack temp;
    Action a;
    while (history.pop(a))
        if (a.orderId != id) temp.push(a);
    while (temp.pop(a))
        history.push(a);
}

void deleteOrder() {
    int id = readInt("Order ID to delete: ");
    Order* o = orders.search(id);
    if (o == NULL) { cout << "Order not found.\n"; return; }

    if (o->status == "Pending") {
        removeFromQueue(id);
        Product* p = catalog.search(o->productID);
        if (p != NULL) p->stock += o->quantity;
        cout << "Order was waiting: removed from the queue and stock restored.\n";
    }
    removeFromHistory(id);
    orders.remove(id);
    cout << "Order #" << id << " deleted completely.\n";
}

void displayWaiting() {
    if (waiting.isEmpty()) {
        cout << "Queue is Empty\n";
        return;
    }
    cout << "Queue elements (front -> rear):\n";
    for (int i = 0; i < waiting.size(); i++) {
        Order* o = orders.search(waiting.idAt(i));
        if (o != NULL) printOrder(*o);
    }
}

void queueStatus() {
    cout << "Size: " << waiting.size() << " / " << QUEUE_SIZE
        << " | Empty: " << (waiting.isEmpty() ? "Yes" : "No")
        << " | Full: " << (waiting.isFull() ? "Yes" : "No") << endl;
    if (!waiting.isEmpty())
        cout << "Front (peek): order #" << waiting.peek()
        << " | Rear (getRear): order #" << waiting.getRear() << endl;
}

void undoLast() {
    Action a;
    if (!history.pop(a)) {
        cout << "Stack Underflow! Nothing to undo.\n";
        return;
    }

    Order* o = orders.search(a.orderId);
    if (o == NULL) {
        cout << "Order #" << a.orderId << " no longer exists. Action skipped.\n";
        return;
    }

    if (a.type == CREATE_ORDER) {
        int id;
        waiting.deleteRear(id);
        Product* p = catalog.search(o->productID);
        if (p != NULL) p->stock += o->quantity;
        orders.remove(a.orderId);
        cout << "Undo: order #" << a.orderId << " removed.\n";
    }
    else {
        o->status = "Pending";
        waiting.insertFront(a.orderId);
        cout << "Undo: order #" << a.orderId << " is Pending again (front of the queue).\n";
    }
}

void stackStatus() {
    cout << "Size: " << history.size() << " / " << STACK_SIZE
        << " | Empty: " << (history.isEmpty() ? "Yes" : "No")
        << " | Full: " << (history.isFull() ? "Yes" : "No") << endl;
    Action a;
    if (history.top(a))
        cout << "Top: " << actionName(a.type) << " - order #" << a.orderId << endl;
}

int main() {
    seedCatalog();

    cout << "=========================================\n"
        << "      Welcome to the Online Store!\n"
        << "=========================================\n"
        << "Available products:\n";
    catalog.display();

    int choice;
    do {
        cout << "\n===== Online Store Order Desk =====\n"
            << "--- Shopping ---\n"
            << "1.  Add product to order\n"
            << "2.  Display catalog\n"
            << "3.  Search product\n"
            << "--- Orders ---\n"
            << "4.  Search order by ID\n"
            << "5.  Delete order\n"
            << "6.  Display orders sorted by ID\n"
            << "7.  Display orders parent first\n"
            << "8.  Display orders children first\n"
            << "--- Fulfillment Queue ---\n"
            << "9.  Fulfill next order\n"
            << "10. Display waiting orders\n"
            << "11. Queue status\n"
            << "--- Undo History ---\n"
            << "12. Undo last action\n"
            << "13. Display history\n"
            << "14. Stack status\n"
            << "--- Admin ---\n"
            << "15. Insert product\n"
            << "16. Delete product\n"
            << "0.  Exit\n";
        choice = readInt("Enter your choice: ");

        switch (choice) {
        case 1:  placeOrder();              break;
        case 2:  catalog.display();         break;
        case 3:  searchProduct();           break;
        case 4:  searchOrder();             break;
        case 5:  deleteOrder();             break;
        case 6:  orders.displayInorder();   break;
        case 7:  orders.displayPreorder();  break;
        case 8:  orders.displayPostorder(); break;
        case 9:  fulfillNext();             break;
        case 10: displayWaiting();          break;
        case 11: queueStatus();             break;
        case 12: undoLast();                break;
        case 13: history.display();         break;
        case 14: stackStatus();             break;
        case 15: insertProduct();           break;
        case 16: deleteProduct();           break;
        case 0:  cout << "Exiting program...\n"; break;
        default: cout << "Invalid Choice\n";
        }
    } while (choice != 0);

    return 0;
}
