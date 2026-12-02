#include <iostream>
#include <string>
#include <vector>
#include <algorithm>
#include <cctype>
using namespace std;

// Member 1  (Contact + DoublyLinkedList) + Mwmber3(BST)


static string lower_GX(const string& s) {
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

// ===================== Member 1 =====================
struct Contact_GX
{
    string name;
    string phone;
    string email;

    Contact_GX* prev;
    Contact_GX* next;

    // added: so prev/next are never left uninitialised
    Contact_GX(string n, string p, string e)
        : name(n), phone(p), email(e), prev(nullptr), next(nullptr) {
    }
};

class DoublyLinkedList_GX
{
private:
    Contact_GX* head;
    Contact_GX* tail;

    // added: case-insensitive order, ties broken by phone
    static bool before_GX(const Contact_GX* a, const Contact_GX* b)
    {
        string x = lower_GX(a->name), y = lower_GX(b->name);
        if (x != y) return x < y;
        return a->phone < b->phone;
    }

public:
    DoublyLinkedList_GX()
    {
        head = nullptr;
        tail = nullptr;
    }

    // added: so the Manager can walk the list (saveToFile)
    Contact_GX* getHead_GX() const { return head; }

    void insertSorted_GX(Contact_GX* newContact)
    {
        // Case 1: Empty list
        if (head == nullptr)
        {
            head = tail = newContact;
            newContact->prev = nullptr;
            newContact->next = nullptr;
            return;
        }

        // Case 2: Insert at beginning
        if (before_GX(newContact, head))
        {
            newContact->next = head;
            newContact->prev = nullptr;
            head->prev = newContact;
            head = newContact;
            return;
        }

        // Case 3: Find correct position
        Contact_GX* current = head;
        while (current->next != nullptr && !before_GX(newContact, current->next))
        {
            current = current->next;
        }
        // Insert after current
        newContact->next = current->next;
        newContact->prev = current;
        if (current->next != nullptr)
        {
            current->next->prev = newContact;
        }
        else
        {
            tail = newContact;
        }
        current->next = newContact;
    }

    void unlink_GX(Contact_GX* contact)
    {
        if (contact == nullptr)
        {
            return;
        }

        // Update previous node
        if (contact->prev != nullptr)
        {
            contact->prev->next = contact->next;
        }
        else
        {
            head = contact->next;
        }

        // Update next node
        if (contact->next != nullptr)
        {
            contact->next->prev = contact->prev;
        }
        else
        {
            tail = contact->prev;
        }
        // Disconnect the contact
        contact->prev = nullptr;
        contact->next = nullptr;
    }

    void displayAll_GX() const
    {
        if (head == nullptr)
        {
            cout << "Contact list is empty.\n";
            return;
        }
        Contact_GX* current = head;
        cout << "\n=== All Contacts (A-Z) ===\n";
        while (current != nullptr)
        {
            cout << current->name << " | "
                << current->phone << " | "
                << current->email << endl;
            current = current->next;
        }
        cout << "==========================\n";
    }

    void reposition_GX(Contact_GX* contact)
    {
        if (contact == nullptr)
        {
            return;
        }
        unlink_GX(contact);
        insertSorted_GX(contact);
    }

     // destructor for delete
    ~DoublyLinkedList_GX()
    {
        Contact_GX* current = head;
        while (current != nullptr)
        {
            Contact_GX* temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }
};

// ===================== Node =====================
struct NodeBST_GX {
    string key;                       
    vector<Contact_GX*> items;         
    NodeBST_GX* left = nullptr;
    NodeBST_GX* right = nullptr;

    explicit NodeBST_GX(string key, Contact_GX* c) : key(key) {
        items.push_back(c);
    }
};

// ===================== BST ======================
class BST_GX {
private:
    NodeBST_GX* root = nullptr;
    int length = 0;                    

    
    void destroy(NodeBST_GX* node) {
        if (node == nullptr) return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~BST_GX() { destroy(root); }

    bool isEmpty() const { return length == 0; }
    int size() const { return length; }

    void insert(Contact_GX* c) {
        if (c == nullptr) return;
        string key = lower_GX(c->name);
        if (root == nullptr) {
            root = new NodeBST_GX(key, c);
            length++;
            return;
        }
        NodeBST_GX* current = root;
        while (true) {
            if (key == current->key) {                
                current->items.push_back(c);
                length++;
                return;
            }
            if (key > current->key) {
                if (current->right == nullptr) {
                    current->right = new NodeBST_GX(key, c);
                    length++;
                    return;
                }
                current = current->right;
            }
            else {
                if (current->left == nullptr) {
                    current->left = new NodeBST_GX(key, c);
                    length++;
                    return;
                }
                current = current->left;
            }
        }
    }

  
    vector<Contact_GX*> search(string name) const {
        string key = lower_GX(name);
        NodeBST_GX* current = root;
        while (current != nullptr) {
            if (key == current->key) return current->items;
            current = (key > current->key) ? current->right : current->left;
        }
        return vector<Contact_GX*>();                 // not found
    }

    
    // Call BEFORE changing c->name (it searches by the current name)
    void erase(Contact_GX* c) {
        if (c == nullptr) return;
        string key = lower_GX(c->name);
        NodeBST_GX* current = root;
        NodeBST_GX* parent = nullptr;

        // 1) search for the node
        while (current != nullptr && current->key != key) {
            parent = current;
            current = (key > current->key) ? current->right : current->left;
        }
        if (current == nullptr) return;               

        // 2) remove only this contact's pointer
        vector<Contact_GX*>::iterator it = find(current->items.begin(), current->items.end(), c);
        if (it == current->items.end()) return;      
        current->items.erase(it);
        length--;
        if (!current->items.empty()) return;         

        // 3) node is empty: delete it from the tree
        // two children: replace with in-order successor
        if (current->left != nullptr && current->right != nullptr) {
            NodeBST_GX* succParent = current;
            NodeBST_GX* succ = current->right;
            while (succ->left != nullptr) {
                succParent = succ;
                succ = succ->left;
            }
            current->key = succ->key;
            current->items = succ->items;
            current = succ;
            parent = succParent;
        }

        // zero or one child
        NodeBST_GX* child = (current->left != nullptr) ? current->left : current->right;
        if (parent == nullptr) {
            root = child;
        }
        else if (parent->left == current) {
            parent->left = child;
        }
        else {
            parent->right = child;
        }

        delete current;
    }
};
