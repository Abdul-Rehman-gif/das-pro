#include <iostream>
#include <string>
using namespace std;

// 1. Node Create 
struct BaggageNode {
    int baggageId;        
    bool isRed;           
    BaggageNode* left;
    BaggageNode* right;

   
    BaggageNode(int id) : baggageId(id), isRed(true), left(nullptr), right(nullptr) {}
};

class BaggageSystem {
private:
    BaggageNode* root;

    // Helper functions 
    bool isNodeRed(BaggageNode* node) { return (node == nullptr) ? false : node->isRed; }
    void setNodeColor(BaggageNode* node, bool isRed) { if (node) node->isRed = isRed; }

    // REBALANCING ROTATION UTILITIES
    BaggageNode* rotateLeft(BaggageNode* x) {
        BaggageNode* y = x->right;
        x->right = y->left;
        y->left = x;
        return y;
    }

    BaggageNode* rotateRight(BaggageNode* y) {
        BaggageNode* x = y->left;
        y->left = x->right;
        x->right = y;
        return x;
    }

    //  RECURSIVE BAGGAGE SCANNING (INSERTION ENGINE) 
    BaggageNode* insertRecursive(BaggageNode* node, int id) {
        // Base Case: Open layout spot found in holding bay
        if (node == nullptr) return new BaggageNode(id);

        if (id < node->baggageId) {
            node->left = insertRecursive(node->left, id);

            // FIX SECURITY VIOLATIONS ON THE WAY BACK UP THE CALL STACK
            if (isNodeRed(node->left)) {
                // Case A: Left child is Red, and Left-Left grandchild is Red
                if (isNodeRed(node->left->left)) {
                    BaggageNode* uncle = node->right;
                    if (isNodeRed(uncle)) { // Case 1: Uncle is Red -> Recolor
                        setNodeColor(node->left, false);
                        setNodeColor(uncle, false);
                        setNodeColor(node, true);
                    }
                    else { // Case 3: Uncle is Black (LL Line) -> Rotate Right
                        node = rotateRight(node);
                        setNodeColor(node, false);
                        setNodeColor(node->right, true);
                    }
                }
                // Case B: Left child is Red, and Left-Right grandchild is Red
                else if (isNodeRed(node->left->right)) {
                    BaggageNode* uncle = node->right;
                    if (isNodeRed(uncle)) { // Case 1: Uncle is Red -> Recolor
                        setNodeColor(node->left, false);
                        setNodeColor(uncle, false);
                        setNodeColor(node, true);
                    }
                    else { // Case 2: Uncle is Black (LR Triangle) -> Double Rotation
                        node->left = rotateLeft(node->left);
                        node = rotateRight(node);
                        setNodeColor(node, false);
                        setNodeColor(node->right, true);
                    }
                }
            }
        }
        else if (id > node->baggageId) {
            node->right = insertRecursive(node->right, id);

            // FIX SECURITY VIOLATIONS ON THE WAY BACK UP (Mirror Cases)
            if (isNodeRed(node->right)) {
                // Case C: Right child is Red, and Right-Right grandchild is Red
                if (isNodeRed(node->right->right)) {
                    BaggageNode* uncle = node->left;
                    if (isNodeRed(uncle)) {
                        setNodeColor(node->right, false);
                        setNodeColor(uncle, false);
                        setNodeColor(node, true);
                    }
                    else { // RR Line Case -> Rotate Left
                        node = rotateLeft(node);
                        setNodeColor(node, false);
                        setNodeColor(node->left, true);
                    }
                }
                // Case D: Right child is Red, and Right-Left grandchild is Red
                else if (isNodeRed(node->right->left)) {
                    BaggageNode* uncle = node->left;
                    if (isNodeRed(uncle)) {
                        setNodeColor(node->right, false);
                        setNodeColor(uncle, false);
                        setNodeColor(node, true);
                    }
                    else { // RL Triangle Case -> Double Rotation
                        node->right = rotateRight(node->right);
                        node = rotateLeft(node);
                        setNodeColor(node, false);
                        setNodeColor(node->left, true);
                    }
                }
            }
        }
        else {
            std::cout << "\n[!] Error: Duplicate Baggage ID scanned.\n";
        }

        return node;
    }

    // RECURSIVE OFFLOADING BALANCER (DELETION ENGINE)
    BaggageNode* balanceDeletion(BaggageNode* node) {
        if (node == nullptr) return nullptr;

        // Fix Left Side Black-Height Imbalance
        if (node->left && !isNodeRed(node->left) && (node->left->left == nullptr && node->left->right == nullptr)) {
            BaggageNode* sibling = node->right;
            if (isNodeRed(sibling)) {
                node = rotateLeft(node);
                setNodeColor(node, false);
                setNodeColor(node->left, true);
                node->left = balanceDeletion(node->left);
            }
            else if (sibling && !isNodeRed(sibling->left) && !isNodeRed(sibling->right)) {
                setNodeColor(sibling, true);
            }
        }
        // Fix Right Side Black-Height Imbalance (Mirror Case)
        else if (node->right && !isNodeRed(node->right) && (node->right->left == nullptr && node->right->right == nullptr)) {
            BaggageNode* sibling = node->left;
            if (isNodeRed(sibling)) {
                node = rotateRight(node);
                setNodeColor(node, false);
                setNodeColor(node->right, true);
                node->right = balanceDeletion(node->right);
            }
            else if (sibling && !isNodeRed(sibling->left) && !isNodeRed(sibling->right)) {
                setNodeColor(sibling, true);
            }
        }
        return node;
    }

    BaggageNode* getInorderSuccessor(BaggageNode* node) {
        BaggageNode* current = node;
        while (current && current->left != nullptr) current = current->left;
        return current;
    }

    BaggageNode* deleteRecursive(BaggageNode* currRoot, int id, bool& successfullyDeleted) {
        if (currRoot == nullptr) return nullptr;

        if (id < currRoot->baggageId) {

            currRoot->left = deleteRecursive(currRoot->left, id, successfullyDeleted);
        }
        else if (id > currRoot->baggageId) {
            currRoot->right = deleteRecursive(currRoot->right, id, successfullyDeleted);
        }
        else {
            // Target Luggage Record Found
            successfullyDeleted = true;
            if (currRoot->left == nullptr || currRoot->right == nullptr) {
                BaggageNode* temp = currRoot->left ? currRoot->left : currRoot->right;
                if (temp == nullptr) { // No children left
                    temp = currRoot;
                    currRoot = nullptr;
                }
                else { // One structural child path
                    *currRoot = *temp;
                }
                delete temp;
            }
            else { // Two child pathways branching out
                BaggageNode* temp = getInorderSuccessor(currRoot->right);
                currRoot->baggageId = temp->baggageId;
                currRoot->right = deleteRecursive(currRoot->right, temp->baggageId, successfullyDeleted);
            }
        }

        return balanceDeletion(currRoot);
    }

    //SECURITY INVENTORY AUDITING REPORT LINE GENERATORS
    void inorder(BaggageNode* node) {
        if (!node) return;
        inorder(node->left);
        std::cout << node->baggageId << (node->isRed ? "(R)" : "(B)") << " ";
        inorder(node->right);
    }

    void preorder(BaggageNode* node) {
        if (!node) return;
        std::cout << node->baggageId << (node->isRed ? "(R)" : "(B)") << " ";
        preorder(node->left);
        preorder(node->right);
    }

    void postorder(BaggageNode* node) {
        if (!node) return;
        postorder(node->left);
        postorder(node->right);
        cout << node->baggageId << (node->isRed ? "(R)" : "(B)") << " ";
    }

    void printVisualLayout(BaggageNode* currRoot, int space) {
        if (currRoot == nullptr) return;
        space += 7;
        printVisualLayout(currRoot->right, space);
        cout << std::endl;
        for (int i = 7; i < space; i++) cout << " ";
        cout << currRoot->baggageId << (currRoot->isRed ? "[R]" : "[B]") << "\n";
        printVisualLayout(currRoot->left, space);
    }

    void clearTree(BaggageNode* node) {
        if (!node) return;
        clearTree(node->left);
        clearTree(node->right);
        delete node;
    }

public:
    BaggageSystem() : root(nullptr) {}
    ~BaggageSystem() { clearTree(root); }

    // Option 1: Scan New Baggage
    void scanBaggage(int id) {
        root = insertRecursive(root, id);
        root->isRed = false; // System Rule: Root is always Black
    }

    // Option 2: Load Baggage onto Aircraft
    void loadBaggage(int id) {
        bool successfullyDeleted = false;
        root = deleteRecursive(root, id, successfullyDeleted);
        if (root) root->isRed = false;

        if (successfullyDeleted) {
            cout << "\n[*] Baggage ID " << id << " cleared & loaded onto plane successfully.\n";
        }
        else {
            cout << "\n[!] Error: Baggage ID not found in system storage.\n";
        }
    }

    // Option 3: Track Baggage Status
    void trackBaggage(int id) {
        BaggageNode* current = root;
        while (current != nullptr) {
            if (current->baggageId == id) {
                cout << "\n[+] Bag Located! Status: "
                    << (current->isRed ? "Inspection Flagged (RED)" : "Cleared for flight (BLACK)")
                    << "\n";
                return;
            }
            current = (id < current->baggageId) ? current->left : current->right;
        }
        cout << "\n[-] Track Error: Baggage ID tracking registry missing.\n";
    }

    // Option 4: Run System Inventory Audits
    void runAudits() {
        if (!root) { cout << "System holding bays empty.\n"; return; }
        cout << "\n--- SYSTEM INVENTORY TRAVERSALS ---";
        cout << "\nInorder   : "; inorder(root);
        cout << "\nPreorder  : "; preorder(root);
        cout << "\nPostorder : "; postorder(root);
        cout << "\n-----------------------------------\n";
    }

    // Option 5: Visualize Security Structure Layout
    void displayVisualLayout() {
        if (!root) { cout << "Empty tree. No structures to visualize.\n"; return; }
        cout << "\n========== VISUAL SECURITY LAYOUT (Sideways Hierarchy View) ==========\n";
        printVisualLayout(root, 0);
        cout << "=======================================================================\n";
    }
};

int main() {
    BaggageSystem airportSystem;
    int choice, id;

    airportSystem.scanBaggage(10);
    airportSystem.scanBaggage(20);
    airportSystem.scanBaggage(30);
    airportSystem.scanBaggage(15);

    while (true) {
        cout << "\n============================================\n";
        cout << "     AIRPORT BAGGAGE CLAIM & SECURITY SYSTEM\n";
        cout << "============================================\n";
        cout << "1. Scan New Baggage (Insert Node)\n";
        cout << "2. Load Baggage onto Aircraft (Delete Node)\n";
       cout << "3. Track Baggage Status (Search Key)\n";
        cout << "4. Run System Inventory Audits (Traversals)\n";
        cout << "5. Visualize Security Structure Layout (Bonus)\n";
        cout << "6. Shut Down System Console\n";
        cout << "============================================\n";
        cout << "Select Operation Option: ";

        if (!(cin >> choice)) {
            cout << "\n[!] Invalid input choice format parameter typed.\n";
            cin.clear();
            cin.ignore(10000, '\n');
            continue;
        }

        if (choice == 6) break;

        switch (choice) {
        case 1:
            std::cout << "Enter custom layout unique Ticket ID code to scan: ";
            if (cin >> id) airportSystem.scanBaggage(id);
            break;
        case 2:
            std::cout << "Enter Baggage Ticket ID to pull for container dispatch: ";
            if (cin >> id) airportSystem.loadBaggage(id);
            break;
        case 3:
            cout << "Enter tracking ticket query sequence digit: ";
            if (std::cin >> id) airportSystem.trackBaggage(id);
            break;
        case 4:
            airportSystem.runAudits();
            break;
        case 5:
            airportSystem.displayVisualLayout();
            break;
        default:
           cout << "\n[!] System Input selection boundary error detected.\n";
        }
    }

    cout << "\n[*] System Terminal Offline. Securely purging heap allocation layouts.\n";
    return 0;
}