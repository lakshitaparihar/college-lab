#include<stdio.h>
#include<stdlib.h>                 // for malloc() and free()

struct node{
    int data;                       // the value
    struct node *next;              // address of the NEXT node
};

struct node *head=NULL;             // empty list: head points nowhere

int isempty(){
    if (head==NULL){
        return 1;
    }
    else{
        return 0;
    }
}

struct node* createnode(int element){
    struct node *newnode=(struct node*)malloc(sizeof(struct node));
    if(newnode==NULL){              // heap memory ran out
        printf("memory not available!\n");
        exit(1);
    }
    newnode->data=element;
    newnode->next=NULL;             // not linked to anything yet
    return newnode;
}

void insertbeginning(int element){
    struct node *newnode=createnode(element);
    newnode->next=head;             // 1. new node points to old first node
    head=newnode;                   // 2. head now points to new node
}                                   //    (ORDER MATTERS - see notes #4)

void insertend(int element){
    struct node *newnode=createnode(element);
    if(isempty()){                  // empty list: new node IS the list
        head=newnode;
    }
    else{
        struct node *temp=head;
        while(temp->next!=NULL){    // stop AT the last node, not after it
            temp=temp->next;
        }
        temp->next=newnode;         // last node now points to new node
    }
}

void insertposition(int element,int pos){       // pos starts from 1
    if(pos<1){
        printf("invalid position!\n");
    }
    else if(pos==1){                // position 1 = beginning
        insertbeginning(element);
    }
    else{
        struct node *temp=head;
        int i;
        for(i=1;i<pos-1 && temp!=NULL;i++){     // go to node at pos-1
            temp=temp->next;
        }
        if(temp==NULL){             // list was too short
            printf("invalid position!\n");
        }
        else{
            struct node *newnode=createnode(element);
            newnode->next=temp->next;   // 1. new node grabs the rest
            temp->next=newnode;         // 2. previous node points to new
        }
    }
}

void deletebeginning(){
    if(isempty()){
        printf("list underflow!\n");
    }
    else{
        struct node *temp=head;     // remember the old first node
        head=head->next;            // head skips over it
        printf("deleted %d\n",temp->data);
        free(temp);                 // give its memory back
    }
}

void deleteend(){
    if(isempty()){
        printf("list underflow!\n");
    }
    else if(head->next==NULL){      // only ONE node
        printf("deleted %d\n",head->data);
        free(head);
        head=NULL;
    }
    else{
        struct node *temp=head;
        while(temp->next->next!=NULL){  // stop at SECOND-LAST node
            temp=temp->next;
        }
        printf("deleted %d\n",temp->next->data);
        free(temp->next);           // free the last node
        temp->next=NULL;            // second-last becomes the last
    }
}

void deletevalue(int element){
    if(isempty()){
        printf("list underflow!\n");
    }
    else if(head->data==element){   // value is in the first node
        deletebeginning();
    }
    else{
        struct node *temp=head;
        while(temp->next!=NULL && temp->next->data!=element){
            temp=temp->next;        // stop at node BEFORE the target
        }
        if(temp->next==NULL){
            printf("%d not found\n",element);
        }
        else{
            struct node *target=temp->next;
            temp->next=target->next;    // link around the target
            printf("deleted %d\n",target->data);
            free(target);
        }
    }
}

int search(int element){            // returns position, or -1
    struct node *temp=head;
    int pos=1;
    while(temp!=NULL){
        if(temp->data==element){
            return pos;
        }
        temp=temp->next;
        pos++;
    }
    return -1;
}

int count(){
    struct node *temp=head;
    int c=0;
    while(temp!=NULL){
        c++;
        temp=temp->next;
    }
    return c;
}

void display(){
    if(isempty()){
        printf("list is empty\n");
    }
    else{
        struct node *temp=head;     // NEVER move head itself (notes #5)
        while(temp!=NULL){          // stop AFTER the last node
            printf("%d -> ",temp->data);
            temp=temp->next;
        }
        printf("NULL\n");
    }
}

int main(void){
    // 1. empty list
    display();
    deletebeginning();
    deleteend();

    // 2. inserting at both ends
    insertend(20);                  // into empty list
    insertend(30);
    insertbeginning(10);
    insertend(40);
    display();                      // 10 -> 20 -> 30 -> 40 -> NULL

    // 3. insert at position
    insertposition(5,1);            // becomes new first
    insertposition(25,4);           // in the middle
    insertposition(50,7);           // right after the last = end
    insertposition(99,20);          // too far -> invalid
    display();                      // 5 -> 10 -> 20 -> 25 -> 30 -> 40 -> 50 -> NULL
    printf("count = %d\n",count());

    // 4. search
    printf("30 found at position %d\n",search(30));
    printf("99 found at position %d\n",search(99));

    // 5. deleting
    deletebeginning();              // removes 5
    deleteend();                    // removes 50
    deletevalue(25);                // middle
    deletevalue(10);                // first node
    deletevalue(99);                // not there
    display();                      // 20 -> 30 -> 40 -> NULL

    // 6. empty it completely
    deleteend();
    deleteend();
    deleteend();                    // the ONE-node case
    display();
    deleteend();                    // underflow

    return 0;
}



//STUDY NOTES:
/*
 * ====================================================================
 *  1. WHAT IS A LINKED LIST?
 * ====================================================================
 *
 *   A chain of NODES. Each node has two parts:
 *
 *        +------+------+      +------+------+      +------+------+
 *   head->|  10  |  o---+----->|  20  |  o---+----->|  30  | NULL |
 *        +------+------+      +------+------+      +------+------+
 *          data   next          data   next          data   next
 *
 *   head  = address of the FIRST node (NULL means the list is empty)
 *   last node's next = NULL  -> "the chain ends here"
 *
 * ====================================================================
 *  2. WHY NOT JUST AN ARRAY?
 * ====================================================================
 *
 *                     ARRAY                   LINKED LIST
 *   size              fixed (SIZE 5)          grows/shrinks at runtime
 *   memory            one continuous block    nodes scattered, linked
 *   access i-th       arr[i]  O(1)            walk from head  O(n)
 *   insert at start   shift everything  O(n)  change 2 pointers  O(1)
 *   overflow          yes, when full          only if malloc fails
 *   extra memory      none                    one pointer per node
 *
 *   Stack/queue programs had "overflow" because of #define SIZE.
 *   A linked list has no SIZE - it asks for memory one node at a time.
 *
 * ====================================================================
 *  3. THE C TOOLS YOU NEED
 * ====================================================================
 *
 *   struct node *next;    a POINTER to the same type of struct
 *                         (self-referential structure - exam term!)
 *
 *   malloc(sizeof(struct node))
 *                         asks the heap for one node's worth of
 *                         memory, returns its address (or NULL)
 *
 *   free(ptr)             gives that memory back. Every malloc
 *                         should eventually have a free, else
 *                         MEMORY LEAK.
 *
 *   p->data               same as (*p).data
 *                         "go to the node p points at, take data"
 *
 * ====================================================================
 *  4. INSERTION - ORDER OF THE TWO STEPS MATTERS
 * ====================================================================
 *
 *   Insert at beginning:
 *       newnode->next = head;    (1) hold on to the old list FIRST
 *       head = newnode;          (2) then move head
 *
 *   If you swap them:
 *       head = newnode;          head now = newnode
 *       newnode->next = head;    newnode points to ITSELF
 *                                -> the whole old list is LOST
 *
 *   Same rule for insert in the middle:
 *       newnode->next = temp->next;   new node grabs the rest first
 *       temp->next = newnode;         then previous node links to it
 *
 *   RULE: connect the NEW node first, break the OLD link last.
 *
 * ====================================================================
 *  5. TRAVERSAL - ALWAYS USE temp, NEVER MOVE head
 * ====================================================================
 *
 *   struct node *temp = head;
 *   while (temp != NULL) { ...; temp = temp->next; }
 *
 *   If you write head = head->next in display(), after printing,
 *   head is NULL and the list is lost for good (no way back -
 *   nodes only point FORWARD).
 *
 * ====================================================================
 *  6. THE THREE LOOP CONDITIONS  (most common exam mistake)
 * ====================================================================
 *
 *   while (temp != NULL)              stops AFTER last node
 *        -> display, count, search    (need to visit EVERY node)
 *
 *   while (temp->next != NULL)        stops AT the last node
 *        -> insert at end             (need to change last's next)
 *
 *   while (temp->next->next != NULL)  stops at SECOND-LAST node
 *        -> delete at end             (second-last must become last)
 *
 *   Ask yourself: "which node do I need to CHANGE?" - stop there.
 *   To delete a node, you must stand on the node BEFORE it,
 *   because that's the node whose next must change.
 *
 * ====================================================================
 *  7. SPECIAL CASES  (where marks are lost)
 * ====================================================================
 *
 *   empty list (head == NULL):
 *       insert at end  -> head = newnode directly
 *                         (temp->next on NULL = crash / seg fault)
 *       any delete     -> underflow
 *
 *   ONE node (head->next == NULL):
 *       delete at end  -> temp->next->next would read NULL->next
 *                         = crash. Handle it alone: free, head=NULL.
 *
 *   target is the FIRST node:
 *       delete by value / insert at pos 1 -> head itself changes,
 *       so use the "beginning" version.
 *
 *   Position past the end / value not found -> print a message,
 *   don't touch anything.
 *
 * ====================================================================
 *  8. DELETION - THE 3 STEPS
 * ====================================================================
 *
 *       target = temp->next;          (1) remember the node
 *       temp->next = target->next;    (2) link AROUND it
 *       free(target);                 (3) free it LAST
 *
 *   free first and then read target->next = using freed memory
 *   (undefined behaviour - may work on your laptop, fail in lab).
 *
 * ====================================================================
 *  9. TIME COMPLEXITY  (asked every year)
 * ====================================================================
 *
 *   insert at beginning     O(1)
 *   insert at end           O(n)   (must walk to the last node)
 *                                  (O(1) if you also keep a tail pointer)
 *   insert at position      O(n)
 *   delete at beginning     O(1)
 *   delete at end           O(n)
 *   delete by value         O(n)
 *   search                  O(n)   (no binary search - no random access)
 *   display / count         O(n)
 *
 * ====================================================================
 *  10. TYPES OF LINKED LISTS
 * ====================================================================
 *
 *   singly        each node -> next only             (this file)
 *   doubly        each node has prev AND next        (go both ways)
 *   circular      last node's next = head, not NULL  (no end)
 *   circular doubly  both of the above
 *
 * ====================================================================
 *  11. USES
 * ====================================================================
 *   - Implementing stacks and queues WITHOUT a size limit
 *       stack: push = insertbeginning, pop = deletebeginning (both O(1))
 *       queue: enqueue at end (keep a tail), dequeue at beginning
 *   - Polynomial representation (each node = one term)
 *   - Undo history, music playlist (next/previous song -> doubly)
 *   - Adjacency lists for graphs
 */
