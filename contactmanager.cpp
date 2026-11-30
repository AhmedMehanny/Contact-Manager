    #include <iostream>
    #include <string>
    using namespace std;

    struct Contact_GX
    {
        string name;
        string phone;
        string email;

        Contact_GX *prev;
        Contact_GX *next;
    };


    class DoublyLinkedList_GX
    {
    private:
        Contact_GX *head;
        Contact_GX *tail;

    public:
        DoublyLinkedList_GX()
        {
            head = nullptr;
            tail = nullptr;
        }


        void insertSorted_GX(Contact_GX *newContact)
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
            if (newContact->name < head->name)
            {
                newContact->next = head;
                newContact->prev = nullptr;
                head->prev = newContact;
                head = newContact;
                return;
            }

            // Case 3: Find correct position
            Contact_GX *current = head;
            while (current->next != nullptr && current->next->name <= newContact->name)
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


        void unlink_GX(Contact_GX *contact)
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


        void displayAll_GX()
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
            {
                return;
            }
            unlink_GX(contact);
            insertSorted_GX(contact);
        }
        
        // destructor for delete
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