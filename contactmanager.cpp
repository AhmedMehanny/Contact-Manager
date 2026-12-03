#include <iostream>
#include <fstream>
#include <sstream>
#include <string>
#include <vector>
#include <unordered_map>
#include <map>
#include <stack>
#include <algorithm>
#include <cctype>
using namespace std;

static string lower_GX(const string &s)
{
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

// ===================== Member 1: Contact + DoublyLinkedList =====================
struct Contact_GX
{
    string name;
    string phone;
    string email;
    Contact_GX *prev;
    Contact_GX *next;

    Contact_GX(string n, string p, string e)
        : name(n), phone(p), email(e), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList_GX
{
private:
    Contact_GX *head;
    Contact_GX *tail;

    static bool before_GX(const Contact_GX *a, const Contact_GX *b)
    {
        string x = lower_GX(a->name), y = lower_GX(b->name);
        if (x != y)
            return x < y;
        return a->phone < b->phone;
    }

public:
    DoublyLinkedList_GX() : head(nullptr), tail(nullptr) {}

    Contact_GX *getHead_GX() const { return head; }

    void insertSorted_GX(Contact_GX *newContact)
    {
        if (head == nullptr)
        {
            head = tail = newContact;
            newContact->prev = nullptr;
            newContact->next = nullptr;
            return;
        }
        if (before_GX(newContact, head))
        {
            newContact->next = head;
            newContact->prev = nullptr;
            head->prev = newContact;
            head = newContact;
            return;
        }
        Contact_GX *current = head;
        while (current->next != nullptr && !before_GX(newContact, current->next))
        {
            current = current->next;
        }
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

    void unlink_GX(Contact_GX *contact)
    {
        if (contact == nullptr)
            return;
        if (contact->prev != nullptr)
        {
            contact->prev->next = contact->next;
        }
        else
        {
            head = contact->next;
        }
        if (contact->next != nullptr)
        {
            contact->next->prev = contact->prev;
        }
        else
        {
            tail = contact->prev;
        }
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
        Contact_GX *current = head;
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

    void reposition_GX(Contact_GX *contact)
    {
        if (contact == nullptr)
            return;
        unlink_GX(contact);
        insertSorted_GX(contact);
    }

    ~DoublyLinkedList_GX()
    {
        Contact_GX *current = head;
        while (current != nullptr)
        {
            Contact_GX *temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }
};

// ===================== Member 3: BST =====================
struct NodeBST_GX
{
    string key;
    vector<Contact_GX *> items;
    NodeBST_GX *left = nullptr;
    NodeBST_GX *right = nullptr;

    explicit NodeBST_GX(string key, Contact_GX *c) : key(key)
    {
        items.push_back(c);
    }
};

class BST_GX
{
private:
    NodeBST_GX *root = nullptr;
    int length = 0;

    void destroy(NodeBST_GX *node)
    {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~BST_GX() { destroy(root); }

    bool isEmpty() const { return length == 0; }
    int size() const { return length; }

    void insert(Contact_GX *c)
    {
        if (c == nullptr)
            return;
        string key = lower_GX(c->name);
        if (root == nullptr)
        {
            root = new NodeBST_GX(key, c);
            length++;
            return;
        }
        NodeBST_GX *current = root;
        while (true)
        {
            if (key == current->key)
            {
                current->items.push_back(c);
                length++;
                return;
            }
            if (key > current->key)
            {
                if (current->right == nullptr)
                {
                    current->right = new NodeBST_GX(key, c);
                    length++;
                    return;
                }
                current = current->right;
            }
            else
            {
                if (current->left == nullptr)
                {
                    current->left = new NodeBST_GX(key, c);
                    length++;
                    return;
                }
                current = current->left;
            }
        }
    }

    vector<Contact_GX *> search(string name) const
    {
        string key = lower_GX(name);
        NodeBST_GX *current = root;
        while (current != nullptr)
        {
            if (key == current->key)
                return current->items;
            current = (key > current->key) ? current->right : current->left;
        }
        return vector<Contact_GX *>();
    }

    void erase(Contact_GX *c)
    {
        if (c == nullptr)
            return;
        string key = lower_GX(c->name);
        NodeBST_GX *current = root;
        NodeBST_GX *parent = nullptr;

        while (current != nullptr && current->key != key)
        {
            parent = current;
            current = (key > current->key) ? current->right : current->left;
        }
        if (current == nullptr)
            return;

        vector<Contact_GX *>::iterator it = find(current->items.begin(), current->items.end(), c);
        if (it == current->items.end())
            return;
        current->items.erase(it);
        length--;
        if (!current->items.empty())
            return;

        if (current->left != nullptr && current->right != nullptr)
        {
            NodeBST_GX *succParent = current;
            NodeBST_GX *succ = current->right;
            while (succ->left != nullptr)
            {
                succParent = succ;
                succ = succ->left;
            }
            current->key = succ->key;
            current->items = succ->items;
            current = succ;
            parent = succParent;
        }

        NodeBST_GX *child = (current->left != nullptr) ? current->left : current->right;
        if (parent == nullptr)
        {
            root = child;
        }
        else if (parent->left == current)
        {
            parent->left = child;
        }
        else
        {
            parent->right = child;
        }
        delete current;
    }
};

// ===================== Member 2: HashTable_GX (phone lookup) =====================
class HashTable_GX
{
private:
    unordered_map<string, Contact_GX *> table; 

public:
    HashTable_GX() = default;

    HashTable_GX(const HashTable_GX &) = delete;
    HashTable_GX &operator=(const HashTable_GX &) = delete;

    ~HashTable_GX() = default;

    bool insert_GX(Contact_GX *c)
    {
        if (c == nullptr || c->phone.empty())
            return false;
        return table.emplace(c->phone, c).second; 
    }

    Contact_GX *search_GX(const string &phone) const
    {
        unordered_map<string, Contact_GX *>::const_iterator it = table.find(phone);
        return (it != table.end()) ? it->second : nullptr;
    }

    bool contains_GX(const string &phone) const
    {
        return table.find(phone) != table.end();
    }

    bool remove_GX(const string &phone)
    {
        return table.erase(phone) > 0;
    }

    bool updatePhone_GX(const string &oldPhone, const string &newPhone, Contact_GX *c)
    {
        if (c == nullptr || newPhone.empty())
            return false;

        unordered_map<string, Contact_GX *>::iterator oldIt = table.find(oldPhone);
        if (oldIt == table.end() || oldIt->second != c)
            return false;

        if (oldPhone == newPhone)
            return true;
        if (table.find(newPhone) != table.end())
            return false;

        if (!table.emplace(newPhone, c).second)
            return false;
        table.erase(oldPhone);
        return true;
    }

    size_t size_GX() const { return table.size(); }
    bool isEmpty_GX() const { return table.empty(); }
};

// ===================== Trie (prefix search) =====================
struct NodeTrie_GX
{
    map<char, NodeTrie_GX *> children;
    vector<Contact_GX *> items;
};

class Trie_GX
{
private:
    NodeTrie_GX *root;

    void destroy(NodeTrie_GX *node)
    {
        if (node == nullptr)
            return;
        for (map<char, NodeTrie_GX *>::iterator it = node->children.begin(); it != node->children.end(); ++it)
            destroy(it->second);
        delete node;
    }

    void collect(NodeTrie_GX *node, vector<Contact_GX *> &result) const
    {
        for (size_t i = 0; i < node->items.size(); i++)
            result.push_back(node->items[i]);
        for (map<char, NodeTrie_GX *>::const_iterator it = node->children.begin(); it != node->children.end(); ++it)
            collect(it->second, result);
    }

    NodeTrie_GX *walk(const string &key) const
    {
        NodeTrie_GX *current = root;
        for (size_t i = 0; i < key.size(); i++)
        {
            map<char, NodeTrie_GX *>::const_iterator it = current->children.find(key[i]);
            if (it == current->children.end())
                return nullptr;
            current = it->second;
        }
        return current;
    }

public:
    Trie_GX() : root(new NodeTrie_GX()) {}
    Trie_GX(const Trie_GX &) = delete;
    Trie_GX &operator=(const Trie_GX &) = delete;
    ~Trie_GX() { destroy(root); }

    void insert(Contact_GX *c)
    {
        if (c == nullptr)
            return;
        string key = lower_GX(c->name);
        NodeTrie_GX *current = root;
        for (size_t i = 0; i < key.size(); i++)
        {
            if (current->children.find(key[i]) == current->children.end())
                current->children[key[i]] = new NodeTrie_GX();
            current = current->children[key[i]];
        }
        current->items.push_back(c);
    }

    void erase(Contact_GX *c)
    {
        if (c == nullptr)
            return;
        NodeTrie_GX *node = walk(lower_GX(c->name));
        if (node == nullptr)
            return;
        vector<Contact_GX *>::iterator it = find(node->items.begin(), node->items.end(), c);
        if (it != node->items.end())
            node->items.erase(it);
    }

    vector<Contact_GX *> searchPrefix(const string &prefix) const
    {
        vector<Contact_GX *> result;
        NodeTrie_GX *node = walk(lower_GX(prefix));
        if (node != nullptr)
            collect(node, result);
        return result;
    }
};

// ===================== Recently Viewed (last 5, doubly linked list) =====================
struct NodeRecent_GX
{
    Contact_GX *contact;
    NodeRecent_GX *prev;
    NodeRecent_GX *next;

    explicit NodeRecent_GX(Contact_GX *c) : contact(c), prev(nullptr), next(nullptr) {}
};

class RecentlyViewed_GX
{
private:
    NodeRecent_GX *head = nullptr;
    NodeRecent_GX *tail = nullptr;
    int count = 0;
    static const int MAX_SIZE = 5;

    void removeNode(NodeRecent_GX *node)
    {
        if (node->prev != nullptr)
            node->prev->next = node->next;
        else
            head = node->next;
        if (node->next != nullptr)
            node->next->prev = node->prev;
        else
            tail = node->prev;
        delete node;
        count--;
    }

public:
    RecentlyViewed_GX() = default;
    RecentlyViewed_GX(const RecentlyViewed_GX &) = delete;
    RecentlyViewed_GX &operator=(const RecentlyViewed_GX &) = delete;

    ~RecentlyViewed_GX()
    {
        while (head != nullptr)
            removeNode(head);
    }

    void remove(Contact_GX *c)
    {
        for (NodeRecent_GX *cur = head; cur != nullptr; cur = cur->next)
        {
            if (cur->contact == c)
            {
                removeNode(cur);
                return;
            }
        }
    }

    void add(Contact_GX *c)
    {
        if (c == nullptr)
            return;
        remove(c);
        NodeRecent_GX *node = new NodeRecent_GX(c);
        node->next = head;
        if (head != nullptr)
            head->prev = node;
        else
            tail = node;
        head = node;
        count++;
        if (count > MAX_SIZE)
            removeNode(tail);
    }

    void display() const
    {
        if (head == nullptr)
        {
            cout << "No recently viewed contacts.\n";
            return;
        }
        cout << "\n=== Recently Viewed ===\n";
        for (NodeRecent_GX *cur = head; cur != nullptr; cur = cur->next)
        {
            cout << cur->contact->name << " | "
                 << cur->contact->phone << " | "
                 << cur->contact->email << "\n";
        }
        cout << "=======================\n";
    }
};

// ===================== Undo action =====================
struct Action_GX
{
    bool isAdd;
    string name;
    string phone;
    string email;
};

// ===================== Member 4: ContactManager_GX =====================
class ContactManager_GX
{
private:
    DoublyLinkedList_GX list;
    HashTable_GX phoneTable;
    BST_GX nameTree;
    Trie_GX nameTrie;
    RecentlyViewed_GX recent;
    stack<Action_GX> undoStack;

    void removeContact_GX(Contact_GX *target)
    {
        phoneTable.remove_GX(target->phone);
        nameTree.erase(target);
        nameTrie.erase(target);
        recent.remove(target);
        list.unlink_GX(target);
        delete target;
    }

public:
    bool addContact_GX(const string &name, const string &phone, const string &email, bool silent = false)
    {
        if (phoneTable.search_GX(phone) != nullptr)
        {
            if (!silent)
            {
                cout << "[Error] Phone number '" << phone << "' already exists.\n";
            }
            return false;
        }

        Contact_GX *newContact = new Contact_GX(name, phone, email);
        // Register in the hash table first: if it refuses (e.g. empty phone),
        // free the new contact now so it never becomes an orphan in the list/BST.
        if (!phoneTable.insert_GX(newContact))
        {
            delete newContact;
            if (!silent)
            {
                cout << "[Error] Contact could not be added (invalid phone number).\n";
            }
            return false;
        }
        list.insertSorted_GX(newContact);
        nameTree.insert(newContact);
        nameTrie.insert(newContact);

        if (!silent)
        {
            Action_GX action = {true, name, phone, email};
            undoStack.push(action);
            cout << "[Success] Contact '" << name << "' added.\n";
        }
        return true;
    }

    void searchByPhone_GX(const string &phone)
    {
        Contact_GX *found = phoneTable.search_GX(phone);
        if (found != nullptr)
        {
            recent.add(found);
            cout << "Found -> Name: " << found->name
                 << " | Phone: " << found->phone
                 << " | Email: " << found->email << "\n";
        }
        else
        {
            cout << "[Not Found] No contact with phone: " << phone << "\n";
        }
    }

    void searchByName_GX(const string &name)
    {
        vector<Contact_GX *> matches = nameTree.search(name);
        if (matches.empty())
        {
            cout << "[Not Found] No contact with name: " << name << "\n";
            return;
        }
        cout << "Match for '" << name << "'\n";
        for (Contact_GX *c : matches)
        {
            recent.add(c);
            cout << "Name: " << c->name
                 << " | Phone: " << c->phone
                 << " | Email: " << c->email << "\n";
        }
    }

    void displayAll_GX() const
    {
        list.displayAll_GX();
    }

    bool updateContact_GX(const string &currentPhone, const string &newName, const string &newPhone, const string &newEmail)
    {
        Contact_GX *target = phoneTable.search_GX(currentPhone);
        if (target == nullptr)
        {
            cout << "[Error] Contact with phone '" << currentPhone << "' not found.\n";
            return false;
        }

        if (!newPhone.empty() && newPhone != target->phone)
        {
            if (!phoneTable.updatePhone_GX(target->phone, newPhone, target))
            {
                cout << "[Error] New phone number '" << newPhone << "' already exists.\n";
                return false;
            }
            target->phone = newPhone;
        }

        if (!newName.empty() && newName != target->name)
        {
            nameTree.erase(target);
            nameTrie.erase(target);
            target->name = newName;
            nameTree.insert(target);
            nameTrie.insert(target);
            list.reposition_GX(target);
        }

        if (!newEmail.empty())
        {
            target->email = newEmail;
        }

        cout << "[Success] Contact updated.\n";
        return true;
    }

    bool deleteContact_GX(const string &phone)
    {
        Contact_GX *target = phoneTable.search_GX(phone);
        if (target == nullptr)
        {
            cout << "[Error] Contact not found.\n";
            return false;
        }

        string deletedName = target->name;
        Action_GX action = {false, target->name, target->phone, target->email};
        undoStack.push(action);
        removeContact_GX(target);

        cout << "[Deleted] Removed contact '" << deletedName << "'.\n";
        return true;
    }

    ~ContactManager_GX() {}

    void saveToFile_GX(const string &filename = "contacts.txt") const
    {
        ofstream outFile(filename);
        if (!outFile.is_open())
        {
            cout << "[Error] Could not open file for saving.\n";
            return;
        }
        Contact_GX *current = list.getHead_GX();
        while (current != nullptr)
        {
            outFile << current->name << "|"
                    << current->phone << "|"
                    << current->email << "\n";
            current = current->next;
        }
        outFile.close();
    }

    void loadFromFile_GX(const string &filename = "contacts.txt")
    {
        ifstream inFile(filename);
        if (!inFile.is_open())
        {
            return;
        }
        string line;
        while (getline(inFile, line))
        {
            if (line.empty())
                continue;
            stringstream ss(line);
            string name, phone, email;
            if (getline(ss, name, '|') && getline(ss, phone, '|') && getline(ss, email))
            {
                addContact_GX(name, phone, email, true);
            }
        }
        inFile.close();
    }

    void searchByPrefix_GX(const string &prefix) const
    {
        vector<Contact_GX *> matches = nameTrie.searchPrefix(prefix);
        if (matches.empty())
        {
            cout << "[Not Found] No contact with name prefix: " << prefix << "\n";
            return;
        }
        cout << "--- Matches for '" << prefix << "' ---\n";
        for (size_t i = 0; i < matches.size(); i++)
        {
            cout << "Name: " << matches[i]->name
                 << " | Phone: " << matches[i]->phone
                 << " | Email: " << matches[i]->email << "\n";
        }
    }

    void showRecentlyViewed_GX() const
    {
        recent.display();
    }

    bool undo_GX()
    {
        if (undoStack.empty())
        {
            cout << "[Info] Nothing to undo.\n";
            return false;
        }
        Action_GX action = undoStack.top();
        undoStack.pop();

        if (action.isAdd)
        {
            Contact_GX *target = phoneTable.search_GX(action.phone);
            if (target == nullptr)
            {
                cout << "[Error] Cannot undo: contact with phone '" << action.phone << "' no longer exists.\n";
                return false;
            }
            string removedName = target->name;
            removeContact_GX(target);
            cout << "[Undo] Removed contact '" << removedName << "'.\n";
            return true;
        }

        if (!addContact_GX(action.name, action.phone, action.email, true))
        {
            cout << "[Error] Cannot undo: phone '" << action.phone << "' is already in use.\n";
            return false;
        }
        cout << "[Undo] Restored contact '" << action.name << "'.\n";
        return true;
    }
};

// ===================== Member 4: Main Menu =====================
int main()
{
    ContactManager_GX manager;
    const string FILENAME = "contacts.txt";

    manager.loadFromFile_GX(FILENAME);

    int choice = 0;
    while (true)
    {
        cout << "\n1. Add Contact\n"
             << "2. Search by Phone\n"
             << "3. Search by Name\n"
             << "4. Update Contact\n"
             << "5. Delete Contact\n"
             << "6. Display All (A-Z)\n"
             << "7. Undo Last Action\n"
             << "8. Recently Viewed\n"
             << "9. Search by Name Prefix\n"
             << "10. Exit\n"
             << "Choice: ";

        if (!(cin >> choice))
        {
            cin.clear();
            cin.ignore(10000, '\n');
            cout << "[Error] Invalid choice. Please enter a number.\n";
            continue;
        }
        cin.ignore(10000, '\n');

        if (choice == 1)
        {
            string name, phone, email;
            cout << "Enter Name: ";
            getline(cin, name);
            cout << "Enter Phone: ";
            getline(cin, phone);
            cout << "Enter Email: ";
            getline(cin, email);

            if (name.empty() || phone.empty())
            {
                cout << "[Error] Name and phone cannot be empty.\n";
            }
            else if (manager.addContact_GX(name, phone, email))
            {
                manager.saveToFile_GX(FILENAME);
            }
        }
        else if (choice == 2)
        {
            string phone;
            cout << "Enter Phone: ";
            getline(cin, phone);
            manager.searchByPhone_GX(phone);
        }
        else if (choice == 3)
        {
            string name;
            cout << "Enter Name: ";
            getline(cin, name);
            manager.searchByName_GX(name);
        }
        else if (choice == 4)
        {
            string currentPhone, newName, newPhone, newEmail;
            cout << "Enter Current Phone of Contact to Update: ";
            getline(cin, currentPhone);
            cout << "Enter New Name (press Enter to keep current): ";
            getline(cin, newName);
            cout << "Enter New Phone (press Enter to keep current): ";
            getline(cin, newPhone);
            cout << "Enter New Email (press Enter to keep current): ";
            getline(cin, newEmail);

            if (manager.updateContact_GX(currentPhone, newName, newPhone, newEmail))
            {
                manager.saveToFile_GX(FILENAME);
            }
        }
        else if (choice == 5)
        {
            string phone;
            cout << "Enter Phone to Delete: ";
            getline(cin, phone);
            if (manager.deleteContact_GX(phone))
            {
                manager.saveToFile_GX(FILENAME);
            }
        }
        else if (choice == 6)
        {
            manager.displayAll_GX();
        }
        else if (choice == 7)
        {
            if (manager.undo_GX())
            {
                manager.saveToFile_GX(FILENAME);
            }
        }
        else if (choice == 8)
        {
            manager.showRecentlyViewed_GX();
        }
        else if (choice == 9)
        {
            string prefix;
            cout << "Enter Name Prefix: ";
            getline(cin, prefix);
            if (prefix.empty())
            {
                cout << "[Error] Prefix cannot be empty.\n";
            }
            else
            {
                manager.searchByPrefix_GX(prefix);
            }
        }
        else if (choice == 10)
        {
            manager.saveToFile_GX(FILENAME);
            cout << "Exiting...\n";
            break;
        }
        else
        {
            cout << "[Error] Invalid choice. Please select between 1 and 10.\n";
        }
    }

    return 0;
}