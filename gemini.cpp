#include <iostream>
#include <vector>
#include <string>
#include <ctime>
#include <sstream>
#include <unordered_map>
#include <functional> // Required for std::function
#include <stdexcept>  // Required for std::out_of_range
#include <algorithm>  // Required for std::swap

// Using std namespace for simplicity in this single file
using namespace std;

// Forward-declarations are good practice
class TreeNode;
class file;

// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PART 1: FROM-SCRATCH HEAP IMPLEMENTATION
// A generic Max-Heap implementation required for the analytics commands.
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
template <typename T>
class Heap {
private:
    vector<T> data;
    // The comparator function determines the heap's priority.
    // It returns true if the first element has higher priority than the second.
    std::function<bool(const T&, const T&)> comparator;

    // Helper functions for 0-based indexing
    int parent(int i) { return (i - 1) / 2; }
    int leftChild(int i) { return 2 * i + 1; }
    int rightChild(int i) { return 2 * i + 2; }

    // Moves an element up the heap to its correct position.
    void siftUp(int index) {
        while (index > 0 && comparator(data[index], data[parent(index)])) {
            std::swap(data[index], data[parent(index)]);
            index = parent(index);
        }
    }

    // Moves an element down the heap to its correct position.
    void siftDown(int index) {
        int maxIndex = index;
        int l = leftChild(index);
        if (l < data.size() && comparator(data[l], data[maxIndex])) {
            maxIndex = l;
        }
        int r = rightChild(index);
        if (r < data.size() && comparator(data[r], data[maxIndex])) {
            maxIndex = r;
        }
        if (index != maxIndex) {
            std::swap(data[index], data[maxIndex]);
            siftDown(maxIndex);
        }
    }

public:
    Heap(std::function<bool(const T&, const T&)> comp) : comparator(comp) {}

    void insert(T element) {
        data.push_back(element);
        siftUp(data.size() - 1);
    }

    T extractMax() {
        if (data.empty()) throw std::out_of_range("Heap is empty.");
        T result = data[0];
        data[0] = data.back();
        data.pop_back();
        siftDown(0);
        return result;
    }
    
    void clear() {
        data.clear();
    }

    int size() const {
        return data.size();
    }
    
    // Copy constructor to allow making safe temporary copies for printing.
    Heap(const Heap& other) : data(other.data), comparator(other.comparator) {}
};


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PART 2: MODIFIED FILE SYSTEM CLASSES & GLOBALS
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

class TreeNode {
public:
    int version_id;
    string content;
    string message;
    time_t created_timestamp;
    time_t snapshot_timestamp;
    TreeNode *parent;
    vector<TreeNode *> children;

    // Constructor updated to take all necessary info at once.
    TreeNode(string cnt = "", int id = 0, TreeNode* par = nullptr) {
        version_id = id;
        content = cnt;
        message = "";
        created_timestamp = time(nullptr);
        snapshot_timestamp = -1; // Represents "not a snapshot"
        parent = par;
    }
};

class file {
public:
    string filename; // MODIFIED: Added filename for easy access from the heap.
    TreeNode* root;
    TreeNode* active_version;
    map<int, TreeNode*> version_map; // Your custom HashMap will replace this.
    int total_versions;
    time_t lastModificationTime; // MODIFIED: Added to track for the heap.

    // Constructor updated to handle new members.
    file(string name) {
        filename = name;
        root = new TreeNode(); // Creates version 0
        active_version = root;
        total_versions = 1;
        version_map[0] = root;
        lastModificationTime = root->created_timestamp;
    }

    // Destructor to prevent memory leaks by cleaning up the version tree.
    ~file() {
        clear(root);
    }
private:
    void clear(TreeNode* node) {
        if (node == nullptr) return;
        for (TreeNode* child : node->children) {
            clear(child);
        }
        delete node;
    }
};

// --- Global State ---
unordered_map<string, file*> allfiles;

// --- NEW: Global Heaps for Analytics ---
// Heap for RECENT FILES, prioritized by last modification time.
Heap<file*> recentFilesHeap([](const file* a, const file* b) {
    return a->lastModificationTime > b->lastModificationTime;
});

// Heap for BIGGEST TREES, prioritized by total version count.
Heap<file*> biggestTreesHeap([](const file* a, const file* b) {
    return a->total_versions > b->total_versions;
});


// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~
// PART 3: MODIFIED CORE FUNCTIONS & NEW ANALYTICS FUNCTIONS
// ~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~~

// NEW: Helper function to keep heaps synchronized after any modification.
void rebuildHeaps() {
    recentFilesHeap.clear();
    biggestTreesHeap.clear();
    for (auto const& pair : allfiles) {
        recentFilesHeap.insert(pair.second);
        biggestTreesHeap.insert(pair.second);
    }
}

// MODIFIED: createfile now updates the heaps.
void createfile(string filename) {
    if (allfiles.count(filename)) {
        cout << "Error: File '" << filename << "' already exists." << endl;
        return;
    }
    file* new_file_pointer = new file(filename);
    allfiles[filename] = new_file_pointer;

    // Finalize initial snapshot setup.
    new_file_pointer->root->message = "Initial empty snapshot.";
    new_file_pointer->root->snapshot_timestamp = time(nullptr);
    new_file_pointer->lastModificationTime = new_file_pointer->root->snapshot_timestamp;

    // Add the new file to our analytics heaps.
    recentFilesHeap.insert(new_file_pointer);
    biggestTreesHeap.insert(new_file_pointer);

    cout << "Success: Created file '" << filename << "'." << endl;
}

bool issnapshot(TreeNode* node) {
    return (node->snapshot_timestamp != -1);
}

// MODIFIED: insertdata now updates the heaps.
void insertdata(string filename, string contentnew) {
    if (!allfiles.count(filename)) {
        cout << "Error: File '" << filename << "' not found." << endl;
        return;
    }
    file* filepointer = allfiles[filename];
    TreeNode* curr_version = filepointer->active_version;

    if (issnapshot(curr_version)) {
        // Corrected Bug: Must pass children vector by reference (&).
        vector<TreeNode*>& children_vector = curr_version->children;
        string new_content = curr_version->content + contentnew;
        
        // Corrected Bug: Version ID must be unique.
        int new_id = filepointer->total_versions;
        TreeNode* child = new TreeNode(new_content, new_id, curr_version);
        
        filepointer->active_version = child;
        filepointer->version_map[new_id] = child;
        filepointer->total_versions++;
        children_vector.push_back(child);

        // Update modification time and rebuild heaps to reflect changes.
        filepointer->lastModificationTime = child->created_timestamp;
        rebuildHeaps();
        
        cout << "Success: New version " << child->version_id << " created." << endl;
    } else {
        curr_version->content += contentnew;
        
        // Update modification time and rebuild heaps.
        filepointer->lastModificationTime = time(nullptr);
        curr_version->created_timestamp = filepointer->lastModificationTime;
        rebuildHeaps();

        cout << "Success: Version " << curr_version->version_id << " updated." << endl;
    }
}

// MODIFIED: snapshot now updates the heaps.
void snapshot(string filename, string messagenew) {
    if (!allfiles.count(filename)) {
        cout << "Error: File '" << filename << "' not found." << endl;
        return;
    }
    file* filepointer = allfiles[filename];
    TreeNode* curr_version = filepointer->active_version;

    if (issnapshot(curr_version)) {
        cout << "Info: Version " << curr_version->version_id << " is already a snapshot." << endl;
        return;
    }

    curr_version->snapshot_timestamp = time(nullptr);
    curr_version->message = messagenew;

    // Update modification time and rebuild heaps.
    filepointer->lastModificationTime = curr_version->snapshot_timestamp;
    rebuildHeaps();

    cout << "Success: Snapshot created for version " << curr_version->version_id << "." << endl;
}

void readfile(string filename) {
    if (!allfiles.count(filename)) { cout << "Error: File not found." << endl; return; }
    cout << allfiles[filename]->active_version->content << endl;
}

// MODIFIED: updatedata now updates the heaps.
void updatedata(string filename, string contentnew) {
    if (!allfiles.count(filename)) {
        cout << "Error: File not found." << endl;
        return;
    }
    file* filepointer = allfiles[filename];
    TreeNode* curr_version = filepointer->active_version;

    if (issnapshot(curr_version)) {
        vector<TreeNode*>& children_vector = curr_version->children;
        int new_id = filepointer->total_versions;
        // Update replaces content, it does not append.
        TreeNode* child = new TreeNode(contentnew, new_id, curr_version);
        
        filepointer->active_version = child;
        filepointer->version_map[new_id] = child;
        filepointer->total_versions++;
        children_vector.push_back(child);

        // Update modification time and rebuild heaps.
        filepointer->lastModificationTime = child->created_timestamp;
        rebuildHeaps();

        cout << "Success: New version " << child->version_id << " created." << endl;
    } else {
        curr_version->content = contentnew;
        
        // Update modification time and rebuild heaps.
        filepointer->lastModificationTime = time(nullptr);
        curr_version->created_timestamp = filepointer->lastModificationTime;
        rebuildHeaps();

        cout << "Success: Version " << curr_version->version_id << " updated." << endl;
    }
}

// --- NEW: Analytics Functions ---
void listRecentFiles(int num = -1) {
    cout << "--- Files by Most Recent Modification ---" << endl;
    if (recentFilesHeap.size() == 0) {
        cout << "(No files in system)" << endl;
        return;
    }
    // Create a temporary copy of the heap so we don't destroy the original.
    Heap<file*> tempHeap = recentFilesHeap;
    int count = 0;
    while(tempHeap.size() > 0 && (num == -1 || count < num)) {
        file* topFile = tempHeap.extractMax();
        char time_buffer[26];
        ctime_r(&topFile->lastModificationTime, time_buffer);
        string time_str(time_buffer);
        time_str.pop_back(); // Remove newline
        cout << "- " << topFile->filename << " (Modified: " << time_str << ")" << endl;
        count++;
    }
}

void listBiggestTrees(int num) {
    cout << "--- Files by Most Versions ---" << endl;
    if (biggestTreesHeap.size() == 0) {
        cout << "(No files in system)" << endl;
        return;
    }
    // Create a temporary copy.
    Heap<file*> tempHeap = biggestTreesHeap;
    int count = 0;
    while(tempHeap.size() > 0 && (count < num)) {
        file* topFile = tempHeap.extractMax();
        cout << "- " << topFile->filename << " (" << topFile->total_versions << " versions)" << endl;
        count++;
    }
}


// --- MAIN FUNCTION ---
int main() {
    string line;
    cout << "Time-Travelling File System Initialized." << endl;
    cout << "Commands: createfile, readfile, insertdata, updatedata, snapshot, recentfiles [num], biggesttrees [num], exit" << endl;

    while (true) {
        cout << "> ";
        if (!getline(cin, line)) break;

        stringstream ss(line);
        string command, filename, content;
        int num;
        ss >> command;

        if (command == "createfile") {
            ss >> filename; createfile(filename);
        } else if (command == "readfile") {
            ss >> filename; readfile(filename);
        } else if (command == "insertdata") {
            ss >> filename; getline(ss >> ws, content); insertdata(filename, content);
        } else if (command == "updatedata") {
            ss >> filename; getline(ss >> ws, content); updatedata(filename, content);
        } else if (command == "snapshot") {
            ss >> filename; getline(ss >> ws, content); snapshot(filename, content);
        } else if (command == "recentfiles") {
            if (ss >> num) { listRecentFiles(num); } 
            else { listRecentFiles(); }
        } else if (command == "biggesttrees") {
            if (ss >> num) { listBiggestTrees(num); }
            else { listBiggestTrees(); }
        } else if (command == "exit") {
            break;
        } else if (!command.empty()) {
            cout << "Error: Unknown command." << endl;
        }
    }
    
    // Manual memory cleanup to prevent leaks
    for(auto const& pair : allfiles) {
        delete pair.second;
    }
    return 0;
}

