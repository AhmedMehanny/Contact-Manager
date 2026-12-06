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

static string lower(const string &s)
{
    string r = s;
    for (size_t i = 0; i < r.size(); i++)
        r[i] = (char)tolower((unsigned char)r[i]);
    return r;
}

static bool hasPipe(const string &s)
{
    return s.find('|') != string::npos;
}

struct Contact
{
    string name;
    string phone;
    string email;
    Contact *prev;
    Contact *next;

    Contact(string n, string p, string e)
        : name(n), phone(p), email(e), prev(nullptr), next(nullptr) {}
};

class DoublyLinkedList
{
private:
    Contact *head;
    Contact *tail;

    static bool before(const Contact *a, const Contact *b)
    {
        string x = lower(a->name), y = lower(b->name);
        if (x != y)
            return x < y;
        return a->phone < b->phone;
    }

public:
    DoublyLinkedList() : head(nullptr), tail(nullptr) {}
    DoublyLinkedList(const DoublyLinkedList &) = delete;
    DoublyLinkedList &operator=(const DoublyLinkedList &) = delete;

    Contact *getHead() const { return head; }

    void insertSorted(Contact *newContact)
    {
        if (head == nullptr)
        {
            head = tail = newContact;
            newContact->prev = nullptr;
            newContact->next = nullptr;
            return;
        }
        if (before(newContact, head))
        {
            newContact->next = head;
            newContact->prev = nullptr;
            head->prev = newContact;
            head = newContact;
            return;
        }
        Contact *current = head;
        while (current->next != nullptr && !before(newContact, current->next))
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

    void unlink(Contact *contact)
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

    void displayAll() const
    {
        if (head == nullptr)
        {
            cout << "Contact list is empty.\n";
            return;
        }
        Contact *current = head;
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

    void reposition(Contact *contact)
    {
        if (contact == nullptr)
            return;
        unlink(contact);
        insertSorted(contact);
    }

    ~DoublyLinkedList()
    {
        Contact *current = head;
        while (current != nullptr)
        {
            Contact *temp = current;
            current = current->next;
            delete temp;
        }
        head = nullptr;
        tail = nullptr;
    }
};

struct NodeBST
{
    string key;
    vector<Contact *> items;
    NodeBST *left = nullptr;
    NodeBST *right = nullptr;

    explicit NodeBST(string k, Contact *c) : key(k)
    {
        items.push_back(c);
    }
};

class BST
{
private:
    NodeBST *root = nullptr;
    int length = 0;

    void destroy(NodeBST *node)
    {
        if (node == nullptr)
            return;
        destroy(node->left);
        destroy(node->right);
        delete node;
    }

public:
    ~BST() { destroy(root); }

    bool isEmpty() const { return length == 0; }
    int size() const { return length; }

    void insert(Contact *c)
    {
        if (c == nullptr)
            return;
        string key = lower(c->name);
        if (root == nullptr)
        {
            root = new NodeBST(key, c);
            length++;
            return;
        }
        NodeBST *current = root;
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
                    current->right = new NodeBST(key, c);
                    length++;
                    return;
                }
                current = current->right;
            }
            else
            {
                if (current->left == nullptr)
                {
                    current->left = new NodeBST(key, c);
                    length++;
                    return;
                }
                current = current->left;
            }
        }
    }

    vector<Contact *> search(string name) const
    {
        string key = lower(name);
        NodeBST *current = root;
        while (current != nullptr)
        {
            if (key == current->key)
                return current->items;
            current = (key > current->key) ? current->right : current->left;
        }
        return vector<Contact *>();
    }

    void erase(Contact *c)
    {
        if (c == nullptr)
            return;
        string key = lower(c->name);
        NodeBST *current = root;
        NodeBST *parent = nullptr;

        while (current != nullptr && current->key != key)
        {
            parent = current;
            current = (key > current->key) ? current->right : current->left;
        }
        if (current == nullptr)
            return;

        vector<Contact *>::iterator it = find(current->items.begin(), current->items.end(), c);
        if (it == current->items.end())
            return;
        current->items.erase(it);
        length--;
        if (!current->items.empty())
            return;

        if (current->left != nullptr && current->right != nullptr)
        {
            NodeBST *succParent = current;
            NodeBST *succ = current->right;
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

        NodeBST *child = (current->left != nullptr) ? current->left : current->right;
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

class HashTable
{
private:
    unordered_map<string, Contact *> table;

public:
    HashTable() = default;

    HashTable(const HashTable &) = delete;
    HashTable &operator=(const HashTable &) = delete;

    ~HashTable() = default;

    bool insert(Contact *c)
    {
        if (c == nullptr || c->phone.empty())
            return false;
        return table.emplace(c->phone, c).second;
    }

    Contact *search(const string &phone) const
    {
        unordered_map<string, Contact *>::const_iterator it = table.find(phone);
        return (it != table.end()) ? it->second : nullptr;
    }

    bool contains(const string &phone) const
    {
        return table.find(phone) != table.end();
    }

    bool remove(const string &phone)
    {
        return table.erase(phone) > 0;
    }

    bool updatePhone(const string &oldPhone, const string &newPhone, Contact *c)
    {
        if (c == nullptr || newPhone.empty())
            return false;

        unordered_map<string, Contact *>::iterator oldIt = table.find(oldPhone);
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

    size_t size() const { return table.size(); }
    bool isEmpty() const { return table.empty(); }
};

struct NodeTrie
{
    map<char, NodeTrie *> children;
    vector<Contact *> items;
};

class Trie
{
private:
    NodeTrie *root;

    void destroy(NodeTrie *node)
    {
        if (node == nullptr)
            return;
        for (map<char, NodeTrie *>::iterator it = node->children.begin(); it != node->children.end(); ++it)
            destroy(it->second);
        delete node;
    }

    void collect(NodeTrie *node, vector<Contact *> &result) const
    {
        for (size_t i = 0; i < node->items.size(); i++)
            result.push_back(node->items[i]);
        for (map<char, NodeTrie *>::const_iterator it = node->children.begin(); it != node->children.end(); ++it)
            collect(it->second, result);
    }

    NodeTrie *walk(const string &key) const
    {
        NodeTrie *current = root;
        for (size_t i = 0; i < key.size(); i++)
        {
            map<char, NodeTrie *>::const_iterator it = current->children.find(key[i]);
            if (it == current->children.end())
                return nullptr;
            current = it->second;
        }
        return current;
    }

public:
    Trie() : root(new NodeTrie()) {}
    Trie(const Trie &) = delete;
    Trie &operator=(const Trie &) = delete;
    ~Trie() { destroy(root); }

    void insert(Contact *c)
    {
        if (c == nullptr)
            return;
        string key = lower(c->name);
        NodeTrie *current = root;
        for (size_t i = 0; i < key.size(); i++)
        {
            if (current->children.find(key[i]) == current->children.end())
                current->children[key[i]] = new NodeTrie();
            current = current->children[key[i]];
        }
        current->items.push_back(c);
    }

    void erase(Contact *c)
    {
        if (c == nullptr)
            return;
        NodeTrie *node = walk(lower(c->name));
        if (node == nullptr)
            return;
        vector<Contact *>::iterator it = find(node->items.begin(), node->items.end(), c);
        if (it != node->items.end())
            node->items.erase(it);
    }

    vector<Contact *> searchPrefix(const string &prefix) const
    {
        vector<Contact *> result;
        NodeTrie *node = walk(lower(prefix));
        if (node != nullptr)
            collect(node, result);
        return result;
    }
};

struct NodeRecent
{
    Contact *contact;
    NodeRecent *prev;
    NodeRecent *next;

    explicit NodeRecent(Contact *c) : contact(c), prev(nullptr), next(nullptr) {}
};

class RecentlyViewed
{
private:
    NodeRecent *head = nullptr;
    NodeRecent *tail = nullptr;
    int count = 0;
    static const int MAX_SIZE = 5;

    void removeNode(NodeRecent *node)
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
    RecentlyViewed() = default;
    RecentlyViewed(const RecentlyViewed &) = delete;
    RecentlyViewed &operator=(const RecentlyViewed &) = delete;

    ~RecentlyViewed()
    {
        while (head != nullptr)
            removeNode(head);
    }

    void remove(Contact *c)
    {
        for (NodeRecent *cur = head; cur != nullptr; cur = cur->next)
        {
            if (cur->contact == c)
            {
                removeNode(cur);
                return;
            }
        }
    }

    void add(Contact *c)
    {
        if (c == nullptr)
            return;
        remove(c);
        NodeRecent *node = new NodeRecent(c);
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
        for (NodeRecent *cur = head; cur != nullptr; cur = cur->next)
        {
            cout << cur->contact->name << " | "
                 << cur->contact->phone << " | "
                 << cur->contact->email << "\n";
        }
        cout << "=======================\n";
    }
};

struct Action
{
    bool isAdd;
    string name;
    string phone;
    string email;
};

class ContactManager
{
private:
    DoublyLinkedList list;
    HashTable phoneTable;
    BST nameTree;
    Trie nameTrie;
    RecentlyViewed recent;
    stack<Action> undoStack;

    void removeContact(Contact *target)
    {
        phoneTable.remove(target->phone);
        nameTree.erase(target);
        nameTrie.erase(target);
        recent.remove(target);
        list.unlink(target);
        delete target;
    }

public:
    bool addContact(const string &name, const string &phone, const string &email, bool silent = false)
    {
        if (phoneTable.search(phone) != nullptr)
        {
            if (!silent)
            {
                cout << "[Error] Phone number '" << phone << "' already exists.\n";
            }
            return false;
        }

        Contact *newContact = new Contact(name, phone, email);
        if (!phoneTable.insert(newContact))
        {
            delete newContact;
            if (!silent)
            {
                cout << "[Error] Contact could not be added (invalid phone number).\n";
            }
            return false;
        }
        list.insertSorted(newContact);
        nameTree.insert(newContact);
        nameTrie.insert(newContact);

        if (!silent)
        {
            Action action = {true, name, phone, email};
            undoStack.push(action);
            cout << "[Success] Contact '" << name << "' added.\n";
        }
        return true;
    }

    void searchByPhone(const string &phone)
    {
        Contact *found = phoneTable.search(phone);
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

    void searchByName(const string &name)
    {
        vector<Contact *> matches = nameTree.search(name);
        if (matches.empty())
        {
            cout << "[Not Found] No contact with name: " << name << "\n";
            return;
        }
        cout << "Match for '" << name << "'\n";
        for (Contact *c : matches)
        {
            recent.add(c);
            cout << "Name: " << c->name
                 << " | Phone: " << c->phone
                 << " | Email: " << c->email << "\n";
        }
    }

    void displayAll() const
    {
        list.displayAll();
    }

    bool updateContact(const string &currentPhone, const string &newName, const string &newPhone, const string &newEmail)
    {
        Contact *target = phoneTable.search(currentPhone);
        if (target == nullptr)
        {
            cout << "[Error] Contact with phone '" << currentPhone << "' not found.\n";
            return false;
        }

        if (!newPhone.empty() && newPhone != target->phone)
        {
            if (!phoneTable.updatePhone(target->phone, newPhone, target))
            {
                cout << "[Error] New phone number '" << newPhone << "' already exists.\n";
                return false;
            }
            target->phone = newPhone;
            list.reposition(target);
        }

        if (!newName.empty() && newName != target->name)
        {
            nameTree.erase(target);
            nameTrie.erase(target);
            target->name = newName;
            nameTree.insert(target);
            nameTrie.insert(target);
            list.reposition(target);
        }

        if (!newEmail.empty())
        {
            target->email = newEmail;
        }

        cout << "[Success] Contact updated.\n";
        return true;
    }

    bool deleteContact(const string &phone)
    {
        Contact *target = phoneTable.search(phone);
        if (target == nullptr)
        {
            cout << "[Error] Contact not found.\n";
            return false;
        }

        string deletedName = target->name;
        Action action = {false, target->name, target->phone, target->email};
        undoStack.push(action);
        removeContact(target);

        cout << "[Deleted] Removed contact '" << deletedName << "'.\n";
        return true;
    }

    ~ContactManager() {}

    void saveToFile(const string &filename = "contacts.txt") const
    {
        ofstream outFile(filename);
        if (!outFile.is_open())
        {
            cout << "[Error] Could not open file for saving.\n";
            return;
        }
        Contact *current = list.getHead();
        while (current != nullptr)
        {
            outFile << current->name << "|"
                    << current->phone << "|"
                    << current->email << "\n";
            current = current->next;
        }
        outFile.close();
    }

    void loadFromFile(const string &filename = "contacts.txt")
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
            if (getline(ss, name, '|') && getline(ss, phone, '|'))
            {
                getline(ss, email);
                addContact(name, phone, email, true);
            }
        }
        inFile.close();
    }

    void searchByPrefix(const string &prefix) const
    {
        vector<Contact *> matches = nameTrie.searchPrefix(prefix);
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

    void showRecentlyViewed() const
    {
        recent.display();
    }

    bool undo()
    {
        if (undoStack.empty())
        {
            cout << "[Info] Nothing to undo.\n";
            return false;
        }
        Action action = undoStack.top();
        undoStack.pop();

        if (action.isAdd)
        {
            Contact *target = phoneTable.search(action.phone);
            if (target == nullptr)
            {
                cout << "[Error] Cannot undo: contact with phone '" << action.phone << "' no longer exists.\n";
                return false;
            }
            string removedName = target->name;
            removeContact(target);
            cout << "[Undo] Removed contact '" << removedName << "'.\n";
            return true;
        }

        if (!addContact(action.name, action.phone, action.email, true))
        {
            cout << "[Error] Cannot undo: phone '" << action.phone << "' is already in use.\n";
            return false;
        }
        cout << "[Undo] Restored contact '" << action.name << "'.\n";
        return true;
    }
};

int main()
{
    ContactManager manager;
    const string FILENAME = "contacts.txt";

    manager.loadFromFile(FILENAME);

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
            if (cin.eof())
                break;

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
            else if (hasPipe(name) || hasPipe(phone) || hasPipe(email))
            {
                cout << "[Error] The '|' character is not allowed.\n";
            }
            else if (manager.addContact(name, phone, email))
            {
                manager.saveToFile(FILENAME);
            }
        }
        else if (choice == 2)
        {
            string phone;
            cout << "Enter Phone: ";
            getline(cin, phone);
            manager.searchByPhone(phone);
        }
        else if (choice == 3)
        {
            string name;
            cout << "Enter Name: ";
            getline(cin, name);
            manager.searchByName(name);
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

            if (hasPipe(newName) || hasPipe(newPhone) || hasPipe(newEmail))   
            {
                cout << "[Error] The '|' character is not allowed.\n";
            }
            else if (manager.updateContact(currentPhone, newName, newPhone, newEmail))   
            {
                manager.saveToFile(FILENAME);
            }
        }
        else if (choice == 5)
        {
            string phone;
            cout << "Enter Phone to Delete: ";
            getline(cin, phone);
            if (manager.deleteContact(phone))
            {
                manager.saveToFile(FILENAME);
            }
        }
        else if (choice == 6)
        {
            manager.displayAll();
        }
        else if (choice == 7)
        {
            if (manager.undo())
            {
                manager.saveToFile(FILENAME);
            }
        }
        else if (choice == 8)
        {
            manager.showRecentlyViewed();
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
                manager.searchByPrefix(prefix);
            }
        }
        else if (choice == 10)
        {
            manager.saveToFile(FILENAME);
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