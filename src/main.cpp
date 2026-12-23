#include <iostream>
#include <fstream>
#include <string>
#include <cstdlib>
#include <chrono>
#ifdef _WIN32
#define NOMINMAX
#define WIN32_LEAN_AND_MEAN
#include <windows.h>
#include <psapi.h>          // GetProcessMemoryInfo (compile with -lpsapi)
#endif
using namespace std;

// ================= PART 1: NODES =================
struct lnode {              // linked list ka node
    int info;               // driver ID
    double km;              // distance
    bool available;
    lnode* link;
};

struct node {               // BST aur AVL ka node
    int info;
    double km;
    bool available;
    int height;             // sirf AVL use karta hai
    node* llink;
    node* rlink;
};

// kya driver 1, driver 2 se behtar hai? (kam distance, barabar ho to chhoti ID)
bool isCloser(double km1, int id1, double km2, int id2) {
    return km1 < km2 || (km1 == km2 && id1 < id2);
}

// ================= PART 2: LINKED LIST =================
lnode* insertList(lnode* head, int key, double km, bool available) {
    lnode* temp = new lnode;            // naya node
    temp->info = key;
    temp->km = km;
    temp->available = available;
    temp->link = head;                  // shuru mein lagao
    return temp;                        // yehi naya head hai
}

lnode* searchList(lnode* head, int key) {
    while (head != nullptr && head->info != key)
        head = head->link;
    return head;                        // na mile to nullptr
}

lnode* nearestList(lnode* head) {
    lnode* best = nullptr;
    while (head != nullptr) {
        if (head->available && (best == nullptr || isCloser(head->km, head->info, best->km, best->info)))
            best = head;
        head = head->link;
    }
    return best;
}

lnode* deleteList(lnode* head, int key) {
    if (head == nullptr) return nullptr;
    if (head->info == key) {
        lnode* next = head->link;
        delete head;
        return next;
    }
    head->link = deleteList(head->link, key);
    return head;
}

// ================= PART 3: BST =================
node* createNode(int key, double km, bool available) {
    node* temp = new node;
    temp->info = key;
    temp->km = km;
    temp->available = available;
    temp->height = 1;
    temp->llink = temp->rlink = nullptr;
    return temp;
}

node* insertBST(node* root, int key, double km, bool available) {
    if (root == nullptr) return createNode(key, km, available);
    if (key < root->info)
        root->llink = insertBST(root->llink, key, km, available);
    else if (key > root->info)
        root->rlink = insertBST(root->rlink, key, km, available);
    return root;
}

node* search(node* root, int key) {     // BST aur AVL dono ke liye
    if (root == nullptr || root->info == key) return root;
    if (key < root->info) return search(root->llink, key);
    return search(root->rlink, key);
}

// poora tree dekhna parta hai kyun ke tree ID par sorted hai, distance par nahi
void nearest(node* root, node*& best) {
    if (root == nullptr) return;
    if (root->available && (best == nullptr || isCloser(root->km, root->info, best->km, best->info)))
        best = root;
    nearest(root->llink, best);
    nearest(root->rlink, best);
}

node* findMin(node* current) {
    while (current != nullptr && current->llink != nullptr)
        current = current->llink;
    return current;
}

node* deleteBST(node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->info)
        root->llink = deleteBST(root->llink, key);
    else if (key > root->info)
        root->rlink = deleteBST(root->rlink, key);
    else {
        if (root->llink == nullptr) {           // 0 child ya sirf right child
            node* temp = root->rlink;
            delete root;
            return temp;
        }
        if (root->rlink == nullptr) {           // sirf left child
            node* temp = root->llink;
            delete root;
            return temp;
        }
        node* temp = findMin(root->rlink);      // 2 children: inorder successor
        root->info = temp->info;
        root->km = temp->km;
        root->available = temp->available;
        root->rlink = deleteBST(root->rlink, temp->info);
    }
    return root;
}

// ================= PART 4: AVL =================
int height(node* root) {
    if (root == nullptr) return 0;
    return root->height;
}

void updateHeight(node* root) {
    int l = height(root->llink), r = height(root->rlink);
    root->height = 1 + (l > r ? l : r);
}

int balanceFactor(node* root) {
    return height(root->llink) - height(root->rlink);
}

node* rotateRight(node* y) {
    node* x = y->llink;
    y->llink = x->rlink;
    x->rlink = y;
    updateHeight(y);
    updateHeight(x);
    return x;
}

node* rotateLeft(node* x) {
    node* y = x->rlink;
    x->rlink = y->llink;
    y->llink = x;
    updateHeight(x);
    updateHeight(y);
    return y;
}

node* balance(node* root) {             // insert aur delete dono ke baad
    updateHeight(root);
    int bf = balanceFactor(root);
    if (bf > 1) {                       // left side bhari
        if (balanceFactor(root->llink) < 0)
            root->llink = rotateLeft(root->llink);      // LR case
        return rotateRight(root);                       // LL case
    }
    if (bf < -1) {                      // right side bhari
        if (balanceFactor(root->rlink) > 0)
            root->rlink = rotateRight(root->rlink);     // RL case
        return rotateLeft(root);                        // RR case
    }
    return root;
}

node* insertAVL(node* root, int key, double km, bool available) {
    if (root == nullptr) return createNode(key, km, available);
    if (key < root->info)
        root->llink = insertAVL(root->llink, key, km, available);
    else if (key > root->info)
        root->rlink = insertAVL(root->rlink, key, km, available);
    return balance(root);
}

node* deleteAVL(node* root, int key) {
    if (root == nullptr) return nullptr;
    if (key < root->info)
        root->llink = deleteAVL(root->llink, key);
    else if (key > root->info)
        root->rlink = deleteAVL(root->rlink, key);
    else {
        if (root->llink == nullptr) {
            node* temp = root->rlink;
            delete root;
            return temp;
        }
        if (root->rlink == nullptr) {
            node* temp = root->llink;
            delete root;
            return temp;
        }
        node* temp = findMin(root->rlink);
        root->info = temp->info;
        root->km = temp->km;
        root->available = temp->available;
        root->rlink = deleteAVL(root->rlink, temp->info);
    }
    return balance(root);
}

void deleteTree(node* root) {
    if (root == nullptr) return;
    deleteTree(root->llink);
    deleteTree(root->rlink);
    delete root;
}

void clearList(lnode* head) {
    while (head != nullptr) {
        lnode* next = head->link;
        delete head;
        head = next;
    }
}

// ================= PART 5: TIMER aur FILE LOAD =================
typedef chrono::steady_clock::time_point timePoint;

timePoint now() {
    return chrono::steady_clock::now();
}

double msSince(timePoint start) {       // kitne milliseconds guzre
    return chrono::duration<double, milli>(now() - start).count();
}

void loadData(int n, lnode*& head, node*& bst, node*& avl,
              double& listMs, double& bstMs, double& avlMs) {
    string path = "data/drivers_" + to_string(n) + ".csv";
    ifstream in(path);
    string heading;
    if (!getline(in, heading)) {
        cout << "File nahi mili: " << path << " (pehle generate_data.cpp chalayein)\n";
        exit(1);
    }
    int* id = new int[n];
    double* km = new double[n];
    int* av = new int[n];
    char comma;
    for (int i = 0; i < n; i++) {
        if (!(in >> id[i] >> comma >> km[i] >> comma >> av[i])) {
            cout << "File mein data kam ya kharab hai: " << path << "\n";
            exit(1);
        }
    }
    timePoint start = now();
    for (int i = 0; i < n; i++) head = insertList(head, id[i], km[i], av[i]);
    listMs = msSince(start);

    start = now();
    for (int i = 0; i < n; i++) bst = insertBST(bst, id[i], km[i], av[i]);
    bstMs = msSince(start);

    start = now();
    for (int i = 0; i < n; i++) avl = insertAVL(avl, id[i], km[i], av[i]);
    avlMs = msSince(start);

    delete[] id;
    delete[] km;
    delete[] av;
}

// ================= PART 6: PEAK RAM =================
// is process ne ab tak sab se zyada kitni RAM li (MB)
double peakRamMB() {
#ifdef _WIN32
    PROCESS_MEMORY_COUNTERS pmc;
    if (!GetProcessMemoryInfo(GetCurrentProcess(), &pmc, sizeof(pmc))) return -1;
    return pmc.PeakWorkingSetSize / (1024.0 * 1024.0);
#else
    ifstream status("/proc/self/status");   // Linux
    string word;
    while (status >> word)
        if (word == "VmHWM:") { double kb; status >> kb; return kb / 1024.0; }
    return -1;
#endif
}

// alag process mein sirf EK structure banti hai, is liye peak sirf usi ka hota hai
int measureMemory(string name, int n) {
    double base = peakRamMB();              // khali program ki RAM
    ifstream in("data/drivers_" + to_string(n) + ".csv");
    string heading;
    if (!getline(in, heading)) return 1;

    lnode* head = nullptr;
    node* root = nullptr;
    int id, av;
    double km;
    char comma;
    int count = 0;
    while (in >> id >> comma >> km >> comma >> av) {   // temporary arrays nahi
        if (name == "LinkedList") head = insertList(head, id, km, av);
        else if (name == "BST") root = insertBST(root, id, km, av);
        else root = insertAVL(root, id, km, av);
        count++;
    }
    if (count != n) return 1;

    node* best = nullptr;                   // ek dispatch (recursion stack bhi shamil)
    if (name == "LinkedList") nearestList(head);
    else nearest(root, best);

    double peak = peakRamMB();
    ofstream out("mem_tmp.txt");
    out << peak << ' ' << peak - base << '\n';
    clearList(head);
    deleteTree(root);
    return 0;
}

// program khud ko dobara chalata hai aur child ka result parhta hai
bool runMemory(const string& exe, const string& name, int n, double& peak, double& extra) {
    remove("mem_tmp.txt");
    string cmd = "\"" + exe + "\" mem " + name + " " + to_string(n);
    if (system(cmd.c_str()) != 0) return false;
    ifstream in("mem_tmp.txt");
    bool ok = static_cast<bool>(in >> peak >> extra);
    in.close();
    remove("mem_tmp.txt");
    return ok;
}

// ================= PART 7: BENCHMARK =================
void report(ofstream& csv, string name, int n, double ins, double srch, double disp,
            double mb, long long check, const string& exe) {
    double peak = -1, extra = -1;           // -1 = measure nahi ho saka
    if (!runMemory(exe, name, n, peak, extra))
        cout << "Peak RAM measure nahi hui: " << name << " N=" << n << "\n";
    cout << name << " N=" << n << " insert=" << ins << " search=" << srch
         << " dispatch=" << disp << " ms  node_memory=" << mb << " MB  peak_ram=" << peak
         << " MB  structure_ram=" << extra << " MB  check=" << check << "\n";
    csv << name << ',' << n << ',' << ins << ',' << srch << ',' << disp << ',' << mb
        << ',' << peak << ',' << extra << '\n';
}

void benchmark(const string& exe) {
    ofstream csv("results.csv");
    csv << "structure,N,insert_ms,search_update_ms,dispatch_ms,node_memory_mb,peak_ram_mb,structure_ram_mb\n";
    int sizes[4] = {10000, 25000, 50000, 100000};

    for (int s = 0; s < 4; s++) {
        int n = sizes[s];
        lnode* head = nullptr;
        node* bst = nullptr;
        node* avl = nullptr;
        double listMs, bstMs, avlMs;
        loadData(n, head, bst, avl, listMs, bstMs, avlMs);

        // same 9000 IDs teeno structures ko
        int* keys = new int[9000];
        srand(7);
        for (int i = 0; i < 9000; i++)
            keys[i] = (rand() * 32768LL + rand()) % n + 1;

        // ----- linked list -----
        long long check = 0;
        timePoint start = now();
        for (int i = 0; i < 9000; i++) {
            lnode* d = searchList(head, keys[i]);
            if (d != nullptr) {
                check += d->info;
                if (i % 3 == 0) d->available = keys[i] % 2;     // status update
            }
        }
        double srch = msSince(start);
        start = now();
        for (int i = 0; i < 1000; i++) {
            lnode* d = nearestList(head);
            if (d != nullptr) { d->available = false; check += d->info; }
        }
        report(csv, "LinkedList", n, listMs, srch, msSince(start),
               n * sizeof(lnode) / (1024.0 * 1024.0), check, exe);

        // ----- BST (t = 0) aur AVL (t = 1) -----
        for (int t = 0; t < 2; t++) {
            node* root = (t == 0) ? bst : avl;
            check = 0;
            start = now();
            for (int i = 0; i < 9000; i++) {
                node* d = search(root, keys[i]);
                if (d != nullptr) {
                    check += d->info;
                    if (i % 3 == 0) d->available = keys[i] % 2;
                }
            }
            srch = msSince(start);
            start = now();
            for (int i = 0; i < 1000; i++) {
                node* d = nullptr;
                nearest(root, d);
                if (d != nullptr) { d->available = false; check += d->info; }
            }
            report(csv, t == 0 ? "BST" : "AVL", n, t == 0 ? bstMs : avlMs, srch, msSince(start),
                   n * sizeof(node) / (1024.0 * 1024.0), check, exe);
        }

        delete[] keys;
        clearList(head);
        deleteTree(bst);
        deleteTree(avl);
    }
    cout << "Saved: results.csv\n";
}

// ================= PART 8: MAIN =================
int main(int argc, char* argv[]) {
    if (argc == 4 && string(argv[1]) == "mem")      // memory wala child process
        return measureMemory(argv[2], atoi(argv[3]));

    lnode* head = nullptr;
    node* bst = nullptr;
    node* avl = nullptr;
    double a, b, c;
    loadData(50000, head, bst, avl, a, b, c);

    int choice, key;
    while (true) {
        cout << "\n=== RidePulse ===\n1.Search  2.Add driver  3.Set availability\n"
                "4.Dispatch nearest  5.Delete driver  6.Benchmark  0.Exit\nChoice: ";
        if (!(cin >> choice) || choice == 0) break;

        if (choice == 1) {
            cout << "Driver ID: ";
            if (!(cin >> key)) break;
            node* d = search(avl, key);
            if (d == nullptr) cout << "Not found\n";
            else cout << "ID " << d->info << ", " << d->km << " km, "
                      << (d->available ? "available" : "busy") << "\n";
        }
        else if (choice == 2) {
            double km;
            cout << "New ID and distance: ";
            if (!(cin >> key >> km)) break;
            if (search(avl, key) != nullptr) { cout << "ID already exists\n"; continue; }
            head = insertList(head, key, km, true);
            bst = insertBST(bst, key, km, true);
            avl = insertAVL(avl, key, km, true);
            cout << "Added\n";
        }
        else if (choice == 3) {
            int v;
            cout << "ID and 1=available 0=busy: ";
            if (!(cin >> key >> v)) break;
            if (search(avl, key) == nullptr) { cout << "Not found\n"; continue; }
            searchList(head, key)->available = (v == 1);
            search(bst, key)->available = (v == 1);
            search(avl, key)->available = (v == 1);
            cout << "Updated\n";
        }
        else if (choice == 4) {
            node* d = nullptr;
            nearest(avl, d);
            if (d == nullptr) { cout << "No driver available\n"; continue; }
            cout << "Dispatched ID " << d->info << " (" << d->km << " km)\n";
            d->available = false;
            searchList(head, d->info)->available = false;
            search(bst, d->info)->available = false;
        }
        else if (choice == 5) {
            cout << "Driver ID: ";
            if (!(cin >> key)) break;
            if (search(avl, key) == nullptr) { cout << "Not found\n"; continue; }
            head = deleteList(head, key);
            bst = deleteBST(bst, key);
            avl = deleteAVL(avl, key);
            cout << "Deleted\n";
        }
        else if (choice == 6) benchmark(argv[0]);
        else cout << "Invalid choice\n";
    }
    clearList(head);
    deleteTree(bst);
    deleteTree(avl);
}