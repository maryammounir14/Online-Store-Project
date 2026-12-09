#include <iostream>
#include <iomanip>
#include <string>
#include <limits>
#include <cstdlib>
using namespace std;

const int QUEUE_MAX = 10;
const int STACK_MAX = 100;

const int CREATE_ORDER = 1;
const int CANCEL_ORDER = 2;
const int UPDATE_STATUS = 3;
const int UPDATE_QUANTITY = 4;

struct Product {
    int id;
    string name;
    string category;
    double price;
    int stock;
};

struct ProductNode {
    Product item;
    ProductNode* next;
};

struct Order {
    int id;
    string customer;
    int productId;
    int quantity;
    double unitPrice;
    double total;
    string status;
};

struct OrderNode {
    Order data;
    OrderNode* left;
    OrderNode* right;
};

struct Action {
    int orderId;
    int type;
    string oldValue;
    string newValue;
};

struct OrderQueue {
    int items[QUEUE_MAX];
    int front;
    int rear;
    int count;
};

struct ActionStack {
    Action items[STACK_MAX];
    int top;
};

ProductNode* head = NULL;
int productCount = 0;
OrderNode* root = NULL;
int orderCount = 0;
OrderQueue waiting;
ActionStack history;

int readInt(const string& message) {
    int v;
    while (true) {
        cout << message;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        if (cin.eof()) exit(0);
        cout << "  Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

double readDouble(const string& message) {
    double v;
    while (true) {
        cout << message;
        if (cin >> v) {
            cin.ignore(numeric_limits<streamsize>::max(), '\n');
            return v;
        }
        if (cin.eof()) exit(0);
        cout << "  Invalid input. Please enter a number.\n";
        cin.clear();
        cin.ignore(numeric_limits<streamsize>::max(), '\n');
    }
}

string readText(const string& message) {
    string s;
    while (true) {
        cout << message;
        getline(cin, s);
        if (cin.eof()) exit(0);
        if (!s.empty()) return s;
        cout << "  Input cannot be empty.\n";
    }
}

string actionName(int t) {
    switch (t) {
    case CREATE_ORDER:    return "CREATE_ORDER";
    case CANCEL_ORDER:    return "CANCEL_ORDER";
    case UPDATE_STATUS:   return "UPDATE_STATUS";
    case UPDATE_QUANTITY: return "UPDATE_QUANTITY";
    }
    return "UNKNOWN";
}

void initQueue(OrderQueue& q) {
    q.front = -1;
    q.rear = -1;
    q.count = 0;
}

bool queueEmpty(const OrderQueue& q) { return q.count == 0; }
bool queueFull(const OrderQueue& q) { return q.count == QUEUE_MAX; }
int queueSize(const OrderQueue& q) { return q.count; }

bool enqueue(OrderQueue& q, int id) {
    if (queueFull(q)) return false;
    if (queueEmpty(q)) q.front = q.rear = 0;
    else q.rear = (q.rear + 1) % QUEUE_MAX;
    q.items[q.rear] = id;
    q.count++;
    return true;
}

bool dequeue(OrderQueue& q, int& value) {
    if (queueEmpty(q)) return false;
    value = q.items[q.front];
    if (q.count == 1) q.front = q.rear = -1;
    else q.front = (q.front + 1) % QUEUE_MAX;
    q.count--;
    return true;
}

bool pushFront(OrderQueue& q, int id) {
    if (queueFull(q)) return false;
    if (queueEmpty(q)) q.front = q.rear = 0;
    else q.front = (q.front - 1 + QUEUE_MAX) % QUEUE_MAX;
    q.items[q.front] = id;
    q.count++;
    return true;
}

bool peekFront(const OrderQueue& q, int& value) {
    if (queueEmpty(q)) return false;
    value = q.items[q.front];
    return true;
}

bool peekRear(const OrderQueue& q, int& value) {
    if (queueEmpty(q)) return false;
    value = q.items[q.rear];
    return true;
}

bool queueContains(const OrderQueue& q, int id) {
    for (int i = 0, idx = q.front; i < q.count; i++, idx = (idx + 1) % QUEUE_MAX)
        if (q.items[idx] == id) return true;
    return false;
}

void removeFromQueue(OrderQueue& q, int id) {
    OrderQueue temp;
    initQueue(temp);
    int x;
    while (dequeue(q, x))
        if (x != id) enqueue(temp, x);
    q = temp;
}

void initStack(ActionStack& s) { s.top = -1; }
bool stackEmpty(const ActionStack& s) { return s.top == -1; }
bool stackFull(const ActionStack& s) { return s.top == STACK_MAX - 1; }
int stackSize(const ActionStack& s) { return s.top + 1; }

bool push(ActionStack& s, const Action& a) {
    if (stackFull(s)) return false;
    s.items[++s.top] = a;
    return true;
}

bool pop(ActionStack& s, Action& value) {
    if (stackEmpty(s)) return false;
    value = s.items[s.top--];
    return true;
}

bool peekAction(const ActionStack& s, Action& value) {
    if (stackEmpty(s)) return false;
    value = s.items[s.top];
    return true;
}

ProductNode* findProductNode(int id) {
    ProductNode* p = head;
    while (p != NULL) {
        if (p->item.id == id) return p;
        p = p->next;
    }
    return NULL;
}

Product* findProduct(int id) {
    ProductNode* n = findProductNode(id);
    return n == NULL ? NULL : &(n->item);
}

bool addProduct(const Product& pr) {
    if (pr.id <= 0 || pr.price < 0 || pr.stock < 0) return false;
    if (findProductNode(pr.id) != NULL) return false;
    ProductNode* n = new ProductNode;
    n->item = pr;
    n->next = NULL;
    if (head == NULL) head = n;
    else {
        ProductNode* last = head;
        while (last->next != NULL) last = last->next;
        last->next = n;
    }
    productCount++;
    return true;
}

bool removeProduct(int id) {
    if (head == NULL) return false;
    if (head->item.id == id) {
        ProductNode* old = head;
        head = head->next;
        delete old;
        productCount--;
        return true;
    }
    ProductNode* prev = head;
    ProductNode* cur = head->next;
    while (cur != NULL && cur->item.id != id) {
        prev = cur;
        cur = cur->next;
    }
    if (cur == NULL) return false;
    prev->next = cur->next;
    delete cur;
    productCount--;
    return true;
}

void displayProducts() {
    if (head == NULL) {
        cout << "  Catalog is empty.\n";
        return;
    }
    cout << "  " << left << setw(6) << "ID" << setw(18) << "Name" << setw(14) << "Category"
        << setw(10) << "Price" << setw(8) << "Stock" << "\n";
    cout << "  " << string(56, '-') << "\n";
    ProductNode* p = head;
    while (p != NULL) {
        cout << "  " << left << setw(6) << p->item.id << setw(18) << p->item.name
            << setw(14) << p->item.category << setw(10) << fixed << setprecision(2)
            << p->item.price << setw(8) << p->item.stock << "\n";
        p = p->next;
    }
}

void clearProducts() {
    while (head != NULL) {
        ProductNode* t = head;
        head = head->next;
        delete t;
    }
    productCount = 0;
}

OrderNode* searchOrder(OrderNode* node, int id) {
    if (node == NULL || node->data.id == id) return node;
    if (id < node->data.id) return searchOrder(node->left, id);
    return searchOrder(node->right, id);
}

OrderNode* insertOrder(OrderNode* node, const Order& o, bool& inserted) {
    if (node == NULL) {
        OrderNode* n = new OrderNode;
        n->data = o;
        n->left = NULL;
        n->right = NULL;
        inserted = true;
        return n;
    }
    if (o.id < node->data.id) node->left = insertOrder(node->left, o, inserted);
    else if (o.id > node->data.id) node->right = insertOrder(node->right, o, inserted);
    else inserted = false;
    return node;
}

OrderNode* minNode(OrderNode* node) {
    while (node->left != NULL) node = node->left;
    return node;
}

OrderNode* deleteOrder(OrderNode* node, int id, bool& deleted) {
    if (node == NULL) {
        deleted = false;
        return NULL;
    }
    if (id < node->data.id) node->left = deleteOrder(node->left, id, deleted);
    else if (id > node->data.id) node->right = deleteOrder(node->right, id, deleted);
    else {
        deleted = true;
        if (node->left == NULL && node->right == NULL) {
            delete node;
            return NULL;
        }
        if (node->left == NULL) {
            OrderNode* child = node->right;
            delete node;
            return child;
        }
        if (node->right == NULL) {
            OrderNode* child = node->left;
            delete node;
            return child;
        }
        OrderNode* succ = minNode(node->right);
        node->data = succ->data;
        bool dummy;
        node->right = deleteOrder(node->right, succ->data.id, dummy);
    }
    return node;
}

void printOrderRow(const Order& o) {
    cout << "  " << left << setw(8) << o.id << setw(14) << o.customer << setw(8) << o.productId
        << setw(6) << o.quantity << setw(10) << fixed << setprecision(2) << o.total
        << setw(12) << o.status << "\n";
}

void printOrderHeader() {
    cout << "  " << left << setw(8) << "ID" << setw(14) << "Customer" << setw(8) << "Prod"
        << setw(6) << "Qty" << setw(10) << "Total" << setw(12) << "Status" << "\n";
    cout << "  " << string(58, '-') << "\n";
}

void inorder(OrderNode* n) {
    if (n == NULL) return;
    inorder(n->left);
    printOrderRow(n->data);
    inorder(n->right);
}

void preorder(OrderNode* n) {
    if (n == NULL) return;
    printOrderRow(n->data);
    preorder(n->left);
    preorder(n->right);
}

void postorder(OrderNode* n) {
    if (n == NULL) return;
    postorder(n->left);
    postorder(n->right);
    printOrderRow(n->data);
}

void collectOrders(OrderNode* n, Order arr[], int& k) {
    if (n == NULL) return;
    collectOrders(n->left, arr, k);
    arr[k++] = n->data;
    collectOrders(n->right, arr, k);
}

bool hasPendingForProduct(OrderNode* n, int productId) {
    if (n == NULL) return false;
    if (n->data.productId == productId && n->data.status == "Pending") return true;
    return hasPendingForProduct(n->left, productId) || hasPendingForProduct(n->right, productId);
}

void deleteTree(OrderNode* n) {
    if (n == NULL) return;
    deleteTree(n->left);
    deleteTree(n->right);
    delete n;
}

void insertionSort(Order arr[], int n, int key, bool ascending) {
    for (int i = 1; i < n; i++) {
        Order cur = arr[i];
        int j = i - 1;
        while (j >= 0) {
            bool shift;
            if (key == 1) shift = ascending ? arr[j].total > cur.total : arr[j].total < cur.total;
            else shift = ascending ? arr[j].customer > cur.customer : arr[j].customer < cur.customer;
            if (!shift) break;
            arr[j + 1] = arr[j];
            j--;
        }
        arr[j + 1] = cur;
    }
}

bool historyFullWarning() {
    if (stackFull(history)) {
        cout << "  Undo history is full (" << STACK_MAX << "). Clear it first.\n";
        return true;
    }
    return false;
}

void addProductMenu() {
    Product p;
    p.id = readInt("  Product ID: ");
    if (p.id <= 0) { cout << "  ID must be positive.\n"; return; }
    if (findProduct(p.id) != NULL) { cout << "  Duplicate product ID.\n"; return; }
    p.name = readText("  Name: ");
    p.category = readText("  Category: ");
    p.price = readDouble("  Price: ");
    p.stock = readInt("  Stock: ");
    if (p.price < 0 || p.stock < 0) { cout << "  Price and stock cannot be negative.\n"; return; }
    addProduct(p);
    cout << "  Product added. Catalog size = " << productCount << "\n";
}

void removeProductMenu() {
    if (head == NULL) { cout << "  Catalog is empty.\n"; return; }
    int id = readInt("  Product ID to remove: ");
    if (findProduct(id) == NULL) { cout << "  Product not found.\n"; return; }
    if (hasPendingForProduct(root, id)) {
        cout << "  Cannot remove: there are pending orders for this product.\n";
        return;
    }
    removeProduct(id);
    cout << "  Product removed.\n";
}

void updateProductMenu() {
    if (head == NULL) { cout << "  Catalog is empty.\n"; return; }
    int id = readInt("  Product ID: ");
    Product* p = findProduct(id);
    if (p == NULL) { cout << "  Product not found.\n"; return; }
    double price = readDouble("  New price: ");
    int stock = readInt("  New stock: ");
    if (price < 0 || stock < 0) { cout << "  Values cannot be negative.\n"; return; }
    p->price = price;
    p->stock = stock;
    cout << "  Product updated.\n";
}

void searchProductMenu() {
    if (head == NULL) { cout << "  Catalog is empty.\n"; return; }
    int id = readInt("  Product ID: ");
    Product* p = findProduct(id);
    if (p == NULL) { cout << "  Product not found.\n"; return; }
    cout << "  [" << p->id << "] " << p->name << " | " << p->category << " | Price: "
        << fixed << setprecision(2) << p->price << " | Stock: " << p->stock << "\n";
}

void placeOrder() {
    if (queueFull(waiting)) { cout << "  Fulfillment queue is full (" << QUEUE_MAX << "). Fulfill an order first.\n"; return; }
    if (historyFullWarning()) return;
    if (head == NULL) { cout << "  Catalog is empty. Add products first.\n"; return; }
    Order o;
    o.id = readInt("  Order ID: ");
    if (o.id <= 0) { cout << "  Order ID must be positive.\n"; return; }
    if (searchOrder(root, o.id) != NULL) { cout << "  Duplicate order ID. Order rejected.\n"; return; }
    o.customer = readText("  Customer name: ");
    o.productId = readInt("  Product ID: ");
    Product* p = findProduct(o.productId);
    if (p == NULL) { cout << "  Product not found.\n"; return; }
    o.quantity = readInt("  Quantity: ");
    if (o.quantity <= 0) { cout << "  Quantity must be positive.\n"; return; }
    if (o.quantity > p->stock) { cout << "  Not enough stock. Available: " << p->stock << "\n"; return; }
    o.unitPrice = p->price;
    o.total = p->price * o.quantity;
    o.status = "Pending";
    bool inserted = false;
    root = insertOrder(root, o, inserted);
    orderCount++;
    p->stock -= o.quantity;
    enqueue(waiting, o.id);
    Action a;
    a.orderId = o.id;
    a.type = CREATE_ORDER;
    a.oldValue = "-";
    a.newValue = "Pending";
    push(history, a);
    cout << "  Order placed. Total = " << fixed << setprecision(2) << o.total
        << " | Waiting orders: " << queueSize(waiting) << "\n";
}

void fulfillNext() {
    if (queueEmpty(waiting)) { cout << "  Queue is empty. Nothing to fulfill.\n"; return; }
    if (historyFullWarning()) return;
    int id;
    dequeue(waiting, id);
    OrderNode* n = searchOrder(root, id);
    if (n == NULL) { cout << "  Order record missing.\n"; return; }
    n->data.status = "Shipped";
    Action a;
    a.orderId = id;
    a.type = UPDATE_STATUS;
    a.oldValue = "Pending";
    a.newValue = "Shipped";
    push(history, a);
    cout << "  Fulfilled order #" << id << " for " << n->data.customer << ". Remaining: " << queueSize(waiting) << "\n";
}

void viewQueueMenu() {
    if (queueEmpty(waiting)) { cout << "  Queue is empty.\n"; return; }
    int f, r;
    peekFront(waiting, f);
    peekRear(waiting, r);
    cout << "  Next to fulfill: #" << f << " | Last in line: #" << r << "\n";
    printOrderHeader();
    for (int i = 0, idx = waiting.front; i < waiting.count; i++, idx = (idx + 1) % QUEUE_MAX) {
        OrderNode* n = searchOrder(root, waiting.items[idx]);
        if (n != NULL) printOrderRow(n->data);
    }
    cout << "  (front -> rear)\n";
}

void cancelOrder() {
    if (root == NULL) { cout << "  No orders.\n"; return; }
    if (historyFullWarning()) return;
    int id = readInt("  Order ID to cancel: ");
    OrderNode* n = searchOrder(root, id);
    if (n == NULL) { cout << "  Order not found.\n"; return; }
    if (n->data.status != "Pending") { cout << "  Only pending orders can be cancelled. Status: " << n->data.status << "\n"; return; }
    removeFromQueue(waiting, id);
    Product* p = findProduct(n->data.productId);
    if (p != NULL) p->stock += n->data.quantity;
    n->data.status = "Cancelled";
    Action a;
    a.orderId = id;
    a.type = CANCEL_ORDER;
    a.oldValue = "Pending";
    a.newValue = "Cancelled";
    push(history, a);
    cout << "  Order #" << id << " cancelled and stock restored.\n";
}

void changeQuantity() {
    if (root == NULL) { cout << "  No orders.\n"; return; }
    if (historyFullWarning()) return;
    int id = readInt("  Order ID: ");
    OrderNode* n = searchOrder(root, id);
    if (n == NULL) { cout << "  Order not found.\n"; return; }
    if (n->data.status != "Pending") { cout << "  Only pending orders can be changed.\n"; return; }
    int q = readInt("  New quantity: ");
    if (q <= 0) { cout << "  Quantity must be positive.\n"; return; }
    Product* p = findProduct(n->data.productId);
    if (p == NULL) { cout << "  Product no longer exists.\n"; return; }
    int quantityDifference = q - n->data.quantity;
    if (quantityDifference > p->stock) { cout << "  Not enough stock. Available extra: " << p->stock << "\n"; return; }
    Action a;
    a.orderId = id;
    a.type = UPDATE_QUANTITY;
    a.oldValue = to_string(n->data.quantity);
    a.newValue = to_string(q);
    p->stock -= quantityDifference;
    n->data.quantity = q;
    n->data.total = n->data.unitPrice * q;
    push(history, a);
    cout << "  Quantity updated. New total = " << fixed << setprecision(2) << n->data.total << "\n";
}

void searchOrderMenu() {
    if (root == NULL) { cout << "  No orders.\n"; return; }
    int id = readInt("  Order ID: ");
    OrderNode* n = searchOrder(root, id);
    if (n == NULL) { cout << "  Order not found.\n"; return; }
    printOrderHeader();
    printOrderRow(n->data);
}

void displayOrdersMenu() {
    if (root == NULL) { cout << "  No orders.\n"; return; }
    cout << "  1) In-order  2) Pre-order  3) Post-order\n";
    int c = readInt("  Choice: ");
    if (c < 1 || c > 3) { cout << "  Invalid choice.\n"; return; }
    printOrderHeader();
    if (c == 1) inorder(root);
    else if (c == 2) preorder(root);
    else postorder(root);
}

void removeFinishedRecord() {
    if (root == NULL) { cout << "  No orders.\n"; return; }
    int id = readInt("  Order ID to remove from records: ");
    OrderNode* n = searchOrder(root, id);
    if (n == NULL) { cout << "  Order not found.\n"; return; }
    if (n->data.status == "Pending") { cout << "  Pending orders cannot be removed. Cancel it first.\n"; return; }
    bool deleted = false;
    root = deleteOrder(root, id, deleted);
    if (deleted) orderCount--;
    cout << "  Order record #" << id << " removed.\n";
}

void undoLast() {
    Action a;
    if (!peekAction(history, a)) { cout << "  Nothing to undo - history is empty.\n"; return; }
    OrderNode* n = searchOrder(root, a.orderId);
    if (n == NULL) {
        pop(history, a);
        cout << "  Order #" << a.orderId << " no longer exists. Action discarded.\n";
        return;
    }
    Product* p = findProduct(n->data.productId);
    if (a.type == CREATE_ORDER) {
        if (n->data.status == "Pending") {
            removeFromQueue(waiting, a.orderId);
            if (p != NULL) p->stock += n->data.quantity;
        }
        bool deleted = false;
        root = deleteOrder(root, a.orderId, deleted);
        if (deleted) orderCount--;
        pop(history, a);
        cout << "  UNDO -> order #" << a.orderId << " removed (stock restored).\n";
    }
    else if (a.type == UPDATE_STATUS) {
        if (queueFull(waiting)) { cout << "  Cannot undo: queue is full.\n"; return; }
        n->data.status = a.oldValue;
        pushFront(waiting, a.orderId);
        pop(history, a);
        cout << "  UNDO -> order #" << a.orderId << " back to '" << a.oldValue << "' at the front of the queue.\n";
    }
    else if (a.type == CANCEL_ORDER) {
        if (p == NULL) {
            pop(history, a);
            cout << "  Product no longer exists. Action discarded.\n";
            return;
        }
        if (queueFull(waiting)) { cout << "  Cannot undo: queue is full.\n"; return; }
        if (p->stock < n->data.quantity) { cout << "  Cannot undo: not enough stock.\n"; return; }
        p->stock -= n->data.quantity;
        n->data.status = a.oldValue;
        enqueue(waiting, a.orderId);
        pop(history, a);
        cout << "  UNDO -> cancelled order #" << a.orderId << " restored as '" << a.oldValue << "'.\n";
    }
    else if (a.type == UPDATE_QUANTITY) {
        if (p == NULL) {
            pop(history, a);
            cout << "  Product no longer exists. Action discarded.\n";
            return;
        }
        int oldQ = atoi(a.oldValue.c_str());
        int quantityDifference = oldQ - n->data.quantity;
        if (quantityDifference > p->stock) { cout << "  Cannot undo: not enough stock.\n"; return; }
        p->stock -= quantityDifference;
        n->data.quantity = oldQ;
        n->data.total = n->data.unitPrice * oldQ;
        pop(history, a);
        cout << "  UNDO -> quantity of order #" << a.orderId << " back to " << oldQ << ".\n";
    }
    cout << "  Remaining actions: " << stackSize(history) << "\n";
}

void showHistory() {
    if (stackEmpty(history)) { cout << "  (Undo history is empty)\n"; return; }
    Action top;
    peekAction(history, top);
    cout << "  Last action: " << actionName(top.type) << " on order #" << top.orderId << "\n";
    cout << "  " << left << setw(6) << "Pos" << setw(10) << "OrderID" << setw(18) << "Action"
        << setw(12) << "Old" << setw(12) << "New" << "\n";
    cout << "  " << string(58, '-') << "\n";
    for (int i = history.top; i >= 0; i--) {
        cout << "  " << left << setw(6) << (i == history.top ? "TOP" : to_string(i + 1))
            << setw(10) << history.items[i].orderId << setw(18) << actionName(history.items[i].type)
            << setw(12) << history.items[i].oldValue << setw(12) << history.items[i].newValue << "\n";
    }
}

void sortOrdersMenu() {
    if (root == NULL) { cout << "  No orders to sort.\n"; return; }
    cout << "  Sort by: 1) Total amount  2) Customer name\n";
    int key = readInt("  Choice: ");
    if (key < 1 || key > 2) { cout << "  Invalid choice.\n"; return; }
    cout << "  Order: 1) Ascending  2) Descending\n";
    int dir = readInt("  Choice: ");
    if (dir < 1 || dir > 2) { cout << "  Invalid choice.\n"; return; }
    Order* arr = new Order[orderCount];
    int k = 0;
    collectOrders(root, arr, k);
    insertionSort(arr, k, key, dir == 1);
    printOrderHeader();
    for (int i = 0; i < k; i++) printOrderRow(arr[i]);
    delete[] arr;
}

void showStatus() {
    cout << "  Products in catalog : " << productCount << "\n";
    cout << "  Orders stored (BST) : " << orderCount << (root == NULL ? " (empty)" : "") << "\n";
    cout << "  Queue               : " << queueSize(waiting) << "/" << QUEUE_MAX
        << " | Empty: " << (queueEmpty(waiting) ? "Yes" : "No")
        << " | Full: " << (queueFull(waiting) ? "Yes" : "No") << "\n";
    cout << "  Undo stack          : " << stackSize(history) << "/" << STACK_MAX
        << " | Empty: " << (stackEmpty(history) ? "Yes" : "No")
        << " | Full: " << (stackFull(history) ? "Yes" : "No") << "\n";
}

void clearHistory() {
    initStack(history);
    cout << "  Undo history cleared.\n";
}

void loadSampleProducts() {
    Product a = { 101, "Laptop", "Electronics", 15000.0, 10 };
    Product b = { 102, "Mouse", "Accessories", 250.0, 50 };
    Product c = { 103, "Keyboard", "Accessories", 600.0, 30 };
    Product d = { 104, "Headphones", "Audio", 1200.0, 20 };
    addProduct(a);
    addProduct(b);
    addProduct(c);
    addProduct(d);
}

int main() {
    initQueue(waiting);
    initStack(history);
    loadSampleProducts();
    int choice;
    do {
        cout << "\n========== Online Store Order Desk ==========\n"
            << " 1. Add product             10. Search order by ID\n"
            << " 2. Remove product          11. Display orders (traversals)\n"
            << " 3. Update product          12. Remove finished order record\n"
            << " 4. Search product          13. Undo last action\n"
            << " 5. Display catalog         14. Show undo history\n"
            << " 6. Place order             15. Sort orders\n"
            << " 7. Fulfill next order      16. View waiting queue\n"
            << " 8. Cancel order            17. System status\n"
            << " 9. Change order quantity   18. Clear undo history\n"
            << " 0. Exit\n";
        choice = readInt("Choice: ");
        switch (choice) {
        case 1:  addProductMenu(); break;
        case 2:  removeProductMenu(); break;
        case 3:  updateProductMenu(); break;
        case 4:  searchProductMenu(); break;
        case 5:  displayProducts(); break;
        case 6:  placeOrder(); break;
        case 7:  fulfillNext(); break;
        case 8:  cancelOrder(); break;
        case 9:  changeQuantity(); break;
        case 10: searchOrderMenu(); break;
        case 11: displayOrdersMenu(); break;
        case 12: removeFinishedRecord(); break;
        case 13: undoLast(); break;
        case 14: showHistory(); break;
        case 15: sortOrdersMenu(); break;
        case 16: viewQueueMenu(); break;
        case 17: showStatus(); break;
        case 18: clearHistory(); break;
        case 0:  cout << "Goodbye!\n"; break;
        default: cout << "  Invalid choice, try again.\n";
        }
    } while (choice != 0);
    deleteTree(root);
    clearProducts();
    return 0;
}
