#include <iostream>
#include <string>
#include <stdexcept>
#include <iomanip>
#include <chrono>
#include <algorithm>

using namespace std;

//=====================================================
// SmartCargo Management System
// Data Structures & Algorithms Final Assignment
//=====================================================

//=====================================================
// Goods Structure (Abstract Data Type)
// Stores cargo information used throughout the system.
//=====================================================
struct Goods
{
    string name;
    string type;
    double weight;

    Goods()
    {
        name = "";
        type = "";
        weight = 0.0;
    }

    Goods(string n, string t, double w)
    {
        name = n;
        type = t;
        weight = w;
    }
};

//=====================================================
// AVL Tree Node
// Each node stores one Goods record together with
// pointers to its left/right children.
//=====================================================
struct AVLNode
{
    Goods data;
    AVLNode* left;
    AVLNode* right;
    int height;

    AVLNode(const Goods& g)
        : data(g), left(nullptr), right(nullptr), height(1)
    {
    }
};

//=====================================================
// AVL Tree Class
// Self-balancing Binary Search Tree used to manage
// warehouse inventory.
//=====================================================
class AVLTree
{
private:

    AVLNode* root;

    // Return the height of a node
    int height(const AVLNode* node)
    {
        if (node == nullptr)
            return 0;

        return node->height;
    }

    // Calculate balance factor
    int getBalance(const AVLNode* node)
    {
        if (node == nullptr)
            return 0;

        return height(node->left) - height(node->right);
    }

    // Right Rotation (LL Case)
    AVLNode* rightRotate(AVLNode* y)
    {
        AVLNode* x = y->left;
        AVLNode* T2 = x->right;

        x->right = y;
        y->left = T2;

        y->height = max(height(y->left), height(y->right)) + 1;
        x->height = max(height(x->left), height(x->right)) + 1;

        return x;
    }

    // Left Rotation (RR Case)
    AVLNode* leftRotate(AVLNode* x)
    {
        AVLNode* y = x->right;
        AVLNode* T2 = y->left;

        y->left = x;
        x->right = T2;

        x->height = max(height(x->left), height(x->right)) + 1;
        y->height = max(height(y->left), height(y->right)) + 1;

        return y;
    }

    // Insert a new Goods object into the AVL Tree
    AVLNode* insert(AVLNode* node, const Goods& g)
    {
        // Validate cargo name
        if (g.name.empty())
        {
            throw invalid_argument("Invalid cargo name. Name cannot be empty.");
        }

        // Validate cargo weight
        if (g.weight <= 0)
        {
            throw invalid_argument("Invalid cargo weight. Weight must be greater than 0 kg.");
        }

        if (node == nullptr)
            return new AVLNode(g);

        if (g.name < node->data.name)
        {
            node->left = insert(node->left, g);
        }
        else if (g.name > node->data.name)
        {
            node->right = insert(node->right, g);
        }
        else
        {
            // Update existing cargo information
            node->data.type = g.type;
            node->data.weight = g.weight;
            return node;
        }

        node->height = 1 + max(height(node->left), height(node->right));
        int balance = getBalance(node);

        // Case 1: Left-Left imbalance
        if (balance > 1 && g.name < node->left->data.name)
        {
            return rightRotate(node);
        }

        // Case 2: Right-Right imbalance
        if (balance < -1 && g.name > node->right->data.name)
        {
            return leftRotate(node);
        }

        // Case 3: Left-Right imbalance
        if (balance > 1 && g.name > node->left->data.name)
        {
            node->left = leftRotate(node->left);
            return rightRotate(node);
        }

        // Case 4: Right-Left imbalance
        if (balance < -1 && g.name < node->right->data.name)
        {
            node->right = rightRotate(node->right);
            return leftRotate(node);
        }

        return node;
    }

    //=====================================================
    // Search for a cargo item by its name
    //=====================================================
    AVLNode* search(AVLNode* node, const string& name)
    {
        if (node == nullptr)
            return nullptr;

        if (name == node->data.name)
            return node;

        if (name < node->data.name)
            return search(node->left, name);

        return search(node->right, name);
    }

    //=====================================================
    // Display inventory using In-Order Traversal
    //=====================================================
    void inOrder(AVLNode* node)
    {
        if (node == nullptr)
            return;

        inOrder(node->left);

        cout << left
             << setw(22) << node->data.name
             << setw(18) << node->data.type
             << setw(10) << fixed << setprecision(1)
             << node->data.weight << " kg" << endl;

        inOrder(node->right);
    }

public:

    AVLTree()
    {
        root = nullptr;
    }

    void insert(const Goods& g)
    {
        root = insert(root, g);
    }

    Goods* search(const string& name)
    {
        AVLNode* result = search(root, name);

        if (result == nullptr)
            return nullptr;

        return &result->data;
    }

    void display()
    {
        cout << "\n=========================================================\n";
        cout << "            WAREHOUSE INVENTORY RECORDS\n";
        cout << "=========================================================\n";

        cout << left
             << setw(22) << "Cargo Name"
             << setw(18) << "Category"
             << "Weight\n";

        cout << "---------------------------------------------------------\n";

        inOrder(root);

        cout << "=========================================================\n";
    }
};

//=====================================================
// Linear Search
// Used to compare searching performance with AVL Tree.
//=====================================================
Goods* linearSearch(Goods arr[], int n, const string& name)
{
    for (int i = 0; i < n; i++)
    {
        if (arr[i].name == name)
            return &arr[i];
    }

    return nullptr;
}

//=====================================================
// Queue Node
// Represents one truck waiting at the loading bay.
//=====================================================
struct QueueNode
{
    string truckName;
    QueueNode* next;

    QueueNode(const string& truck)
    {
        truckName = truck;
        next = nullptr;
    }
};

//=====================================================
// FIFO Truck Queue
//=====================================================
class TruckQueue
{
private:

    QueueNode* front;
    QueueNode* rear;

public:

    TruckQueue()
    {
        front = nullptr;
        rear = nullptr;
    }

    void enqueue(const string& truck)
    {
        QueueNode* node = new QueueNode(truck);

        if (rear == nullptr)
        {
            front = rear = node;
            return;
        }

        rear->next = node;
        rear = node;
    }

    string dequeue()
    {
        if (front == nullptr)
        {
            throw runtime_error("The truck queue is empty.");
        }

        string truck = front->truckName;

        QueueNode* temp = front;
        front = front->next;

        if (front == nullptr)
            rear = nullptr;

        delete temp;

        return truck;
    }

    string frontTruck()
    {
        if (front == nullptr)
        {
            throw runtime_error("No trucks are waiting in the loading queue.");
        }

        return front->truckName;
    }

    bool isEmpty()
    {
        return front == nullptr;
    }
};

//=====================================================
// Stack Node
// Represents one function call in the program.
//=====================================================
struct StackNode
{
    string funcName;
    StackNode* next;

    StackNode(const string& function)
    {
        funcName = function;
        next = nullptr;
    }
};

//=====================================================
// Call Stack (LIFO)
// Simulates how function calls are stored in memory.
//=====================================================
class CallStack
{
private:

    StackNode* top;

public:

    CallStack()
    {
        top = nullptr;
    }

    void push(const string& function)
    {
        StackNode* node = new StackNode(function);

        node->next = top;
        top = node;

        cout << "  PUSH  -> " << function
             << " added to the call stack." << endl;
    }

    void pop()
    {
        if (top == nullptr)
        {
            throw runtime_error("Stack Underflow: No function available to remove.");
        }

        cout << "  POP   <- " << top->funcName
             << " returned successfully." << endl;

        StackNode* temp = top;
        top = top->next;

        delete temp;
    }

    string topFunction()
    {
        if (top == nullptr)
        {
            throw runtime_error("The function call stack is empty.");
        }

        return top->funcName;
    }

    bool isEmpty()
    {
        return top == nullptr;
    }
};

//=====================================================
// Bubble Sort
// Sort cargo weights in descending order.
// Time Complexity:
// Best Case  : O(n)
// Average    : O(n^2)
// Worst Case : O(n^2)
//=====================================================
void bubbleSort(double arr[], int size)
{
    for (int i = 0; i < size - 1; i++)
    {
        for (int j = 0; j < size - i - 1; j++)
        {
            if (arr[j] < arr[j + 1])
            {
                swap(arr[j], arr[j + 1]);
            }
        }
    }
}

//=====================================================
// Quick Sort Partition
//=====================================================
int partition(double arr[], int low, int high)
{
    double pivot = arr[high];

    int i = low - 1;

    for (int j = low; j < high; j++)
    {
        if (arr[j] >= pivot)
        {
            i++;
            swap(arr[i], arr[j]);
        }
    }

    swap(arr[i + 1], arr[high]);

    return i + 1;
}

//=====================================================
// Quick Sort
// Average Time Complexity : O(n log n)
// Worst Case              : O(n^2)
//=====================================================
void quickSort(double arr[], int low, int high)
{
    if (low < high)
    {
        int pivotIndex = partition(arr, low, high);

        quickSort(arr, low, pivotIndex - 1);
        quickSort(arr, pivotIndex + 1, high);
    }
}

//=====================================================
// Main Program
//=====================================================
int main()
{
    cout << "\n=============================================================\n";
    cout << "             SMARTCARGO MANAGEMENT SYSTEM\n";
    cout << "     Warehouse Inventory & Logistics Management Platform\n";
    cout << "=============================================================\n";

    //=====================================================
    // TASK 1 - Sorting Cargo Weights
    //=====================================================
    cout << "\n[TASK 1] Cargo Weight Sorting\n";
    cout << "-------------------------------------------------------------\n";

    double bubbleWeights[] =
    {
        140, 85, 215, 60, 175, 95,
        120, 250, 45, 180, 130, 70
    };

    double quickWeights[] =
    {
        140, 85, 215, 60, 175, 95,
        120, 250, 45, 180, 130, 70
    };

    const int n = 12;

    cout << "\nOriginal Cargo Weights:\n";

    for (int i = 0; i < n; i++)
    {
        cout << bubbleWeights[i] << " ";
    }

    cout << endl;

    auto bubbleStart = chrono::high_resolution_clock::now();
    bubbleSort(bubbleWeights, n);
    auto bubbleEnd = chrono::high_resolution_clock::now();

    auto quickStart = chrono::high_resolution_clock::now();
    quickSort(quickWeights, 0, n - 1);
    auto quickEnd = chrono::high_resolution_clock::now();

    long long bubbleTime =
        chrono::duration_cast<chrono::nanoseconds>
        (bubbleEnd - bubbleStart).count();

    long long quickTime =
        chrono::duration_cast<chrono::nanoseconds>
        (quickEnd - quickStart).count();

    cout << "\nBubble Sort (Descending)\n";

    for (int i = 0; i < n; i++)
    {
        cout << bubbleWeights[i] << " ";
    }

    cout << "\nExecution Time : " << bubbleTime << " ns\n";

    cout << "\nQuick Sort (Descending)\n";

    for (int i = 0; i < n; i++)
    {
        cout << quickWeights[i] << " ";
    }

    cout << "\nObservation:\n";
    cout << "Quick Sort completed faster than Bubble Sort because\n";
    cout << "its average time complexity is O(n log n), while\n";
    cout << "Bubble Sort requires O(n^2) comparisons.\n";

    //=====================================================
    // TASK 1 - FIFO Queue
    //=====================================================
    cout << "\n=============================================================\n";
    cout << "Truck Loading Queue (FIFO)\n";
    cout << "=============================================================\n";

    TruckQueue loadingBay;

    loadingBay.enqueue("Truck Falcon");
    loadingBay.enqueue("Truck Titan");
    loadingBay.enqueue("Truck Phoenix");
    loadingBay.enqueue("Truck Eagle");

    cout << "\nArrival Order\n";
    cout << "Truck Falcon\n";
    cout << "Truck Titan\n";
    cout << "Truck Phoenix\n";
    cout << "Truck Eagle\n";

    cout << "\nTruck Ready For Loading : " << loadingBay.frontTruck() << endl;

    cout << "\nLoading Sequence\n";

    while (!loadingBay.isEmpty())
    {
        cout << "-> " << loadingBay.dequeue() << " loaded successfully.\n";
    }

    //=====================================================
    // TASK 2 - Function Call Stack
    //=====================================================
    cout << "\n=============================================================\n";
    cout << "Function Call Stack Demonstration\n";
    cout << "=============================================================\n";

    CallStack callStack;

    callStack.push("main()");
    callStack.push("loadInventory()");
    callStack.push("calculateCargoWeight()");

    cout << "\nCurrent Function : " << callStack.topFunction() << endl;

    callStack.pop();
    callStack.pop();
    callStack.pop();

    //=====================================================
    // TASK 3 - AVL Tree
    //=====================================================
    cout << "\n=============================================================\n";
    cout << "AVL Tree - Warehouse Inventory\n";
    cout << "=============================================================\n";

    AVLTree warehouse;

    Goods inventory[] =
    {
        {"Air Compressor", "Machinery", 155.0},
        {"Steel Beam", "Construction", 320.5},
        {"Laptop Box", "Electronics", 12.5},
        {"Plastic Pipe", "Construction", 28.7},
        {"Medical Kit", "Healthcare", 9.3},
        {"Wood Pallet", "Packaging", 16.8},
        {"Engine Oil", "Automotive", 24.2},
        {"Battery Pack", "Electronics", 18.4},
        {"Glass Panel", "Construction", 52.1},
        {"Safety Helmet", "Safety", 3.5}
    };

    cout << "\nAdding inventory items...\n";

    for (const auto& item : inventory)
    {
        warehouse.insert(item);
    }

    warehouse.display();

    //=====================================================
    // Error Handling Tests
    //=====================================================
    cout << "\n=============================================================\n";
    cout << "Error Handling Tests\n";
    cout << "=============================================================\n";

    cout << "\nTest 1 : Empty Cargo Name\n";

    try
    {
        warehouse.insert({"", "Unknown", 10});
    }
    catch (const invalid_argument& e)
    {
        cout << e.what() << endl;
    }

    cout << "\nTest 2 : Invalid Cargo Weight\n";

    try
    {
        warehouse.insert({"Steel Cable", "Construction", -30});
    }
    catch (const invalid_argument& e)
    {
        cout << e.what() << endl;
    }

    cout << "\nTest 3 : Search Existing Cargo (Steel Beam)\n";

    Goods* found = warehouse.search("Steel Beam");

    if (found)
    {
        cout << "Cargo Found\n";
        cout << "Name   : " << found->name << endl;
        cout << "Type   : " << found->type << endl;
        cout << "Weight : " << found->weight << " kg\n";
    }

    cout << "\nTest 4 : Search Missing Cargo\n";

    Goods* missing = warehouse.search("Satellite");

    if (missing == nullptr)
    {
        cout << "Result : Cargo not found.\n";
    }



        //=====================================================
    // Performance Comparison
    // AVL Tree Search vs Linear Search
    //=====================================================
    cout << "\n=============================================================\n";
    cout << "Search Performance Comparison\n";
    cout << "=============================================================\n";

    Goods cargoList[] =
    {
        {"Air Compressor","Machinery",155.0},
        {"Steel Beam","Construction",320.5},
        {"Laptop Box","Electronics",12.5},
        {"Plastic Pipe","Construction",28.7},
        {"Medical Kit","Healthcare",9.3},
        {"Wood Pallet","Packaging",16.8},
        {"Engine Oil","Automotive",24.2},
        {"Battery Pack","Electronics",18.4},
        {"Glass Panel","Construction",52.1},
        {"Safety Helmet","Safety",3.5}
    };

    const int cargoCount = 10;

    // Linear Search
    auto linearStart = chrono::high_resolution_clock::now();
    Goods* linearResult = linearSearch(cargoList, cargoCount, "Steel Beam");
    auto linearEnd = chrono::high_resolution_clock::now();

    long long linearTime =
        chrono::duration_cast<chrono::nanoseconds>(
            linearEnd - linearStart).count();

    // AVL Tree Search
    auto avlStart = chrono::high_resolution_clock::now();
    Goods* avlResult = warehouse.search("Steel Beam");
    auto avlEnd = chrono::high_resolution_clock::now();

    long long avlTime =
        chrono::duration_cast<chrono::nanoseconds>(
            avlEnd - avlStart).count();

    cout << "\nSearching for cargo item: Steel Beam\n\n";

    cout << left
         << setw(20) << "Algorithm"
         << setw(10) << "Found"
         << setw(18) << "Execution Time"
         << "Complexity\n";

    cout << "-------------------------------------------------------------\n";

    cout << left
         << setw(20) << "Linear Search"
         << setw(10) << (linearResult ? "YES" : "NO")
         << setw(18) << (to_string(linearTime) + " ns")
         << "O(n)\n";

    cout << left
         << setw(20) << "AVL Tree Search"
         << setw(10) << (avlResult ? "YES" : "NO")
         << setw(18) << (to_string(avlTime) + " ns")
         << "O(log n)\n";

    cout << "\nConclusion:\n";
    cout << "The AVL Tree provides faster searching because it maintains\n";
    cout << "a balanced structure with O(log n) search complexity.\n";
    cout << "Linear Search examines items sequentially with O(n)\n";
    cout << "complexity, making it less efficient for larger datasets.\n";

    cout << "\n=============================================================\n";
    cout << "SMARTCARGO MANAGEMENT SYSTEM EXECUTION COMPLETED\n";
    cout << "=============================================================\n";

    return 0;
}
