#include<stdio.h>
#define SIZE 5
int front=-1;
int rear=-1;
int dq[SIZE];

int isempty(){
    if (front==-1){
        return 1;
    }
    else{
        return 0;
    }
}

int isfull(){
    if ((rear+1)%SIZE==front){      // same as circular queue
        return 1;
    }
    else{
        return 0;
    }
}

void insert_rear(int element){      // = normal enqueue
    if(isfull()){
        printf("deque overflow!\n");
    }
    else{
        if(isempty()){
            front=0;
            rear=0;
        }
        else{
            rear=(rear+1)%SIZE;             // rear moves FORWARD
        }
        dq[rear]=element;
    }
}

void insert_front(int element){     // NEW: add at the front
    if(isfull()){
        printf("deque overflow!\n");
    }
    else{
        if(isempty()){
            front=0;
            rear=0;
        }
        else{
            front=(front-1+SIZE)%SIZE;      // front moves BACKWARD, 0 -> 4
        }
        dq[front]=element;
    }
}

void delete_front(){                // = normal dequeue
    if(isempty()){
        printf("deque underflow!\n");
    }
    else{
        printf("deleted %d from front\n",dq[front]);
        if(front==rear){                    // last element
            front=-1;
            rear=-1;
        }
        else{
            front=(front+1)%SIZE;           // front moves FORWARD
        }
    }
}

void delete_rear(){                 // NEW: remove from the rear
    if(isempty()){
        printf("deque underflow!\n");
    }
    else{
        printf("deleted %d from rear\n",dq[rear]);
        if(front==rear){                    // last element
            front=-1;
            rear=-1;
        }
        else{
            rear=(rear-1+SIZE)%SIZE;        // rear moves BACKWARD, 0 -> 4
        }
    }
}

void display(){
    if(isempty()){
        printf("deque is empty\n");
    }
    else{
        int i;
        for(i=front;i!=rear;i=(i+1)%SIZE){
            printf("%d ",dq[i]);
        }
        printf("%d\n",dq[rear]);
    }
}

int main(void){
    // 1. empty deque
    display();
    delete_front();
    delete_rear();

    // 2. insert at both ends
    insert_rear(10);        // 10
    insert_rear(20);        // 10 20
    insert_front(5);        // 5 10 20     <- front wraps 0 -> 4
    insert_front(1);        // 1 5 10 20
    display();

    // 3. fill the last box, then overflow from BOTH ends
    insert_rear(30);        // 1 5 10 20 30
    display();
    insert_rear(99);
    insert_front(99);

    // 4. delete from both ends
    delete_front();         // removes 1
    delete_rear();          // removes 30
    display();              // 5 10 20

    // 5. empty it completely
    delete_rear();
    delete_front();
    delete_rear();
    display();
    delete_front();

    return 0;
}



//STUDY NOTES:
/*
 * ====================================================================
 *  1. WHAT IS A DEQUE?
 * ====================================================================
 *
 *   Queue:  insert at REAR only,  delete at FRONT only   (FIFO)
 *   Stack:  insert & delete at ONE end (top)              (LIFO)
 *   Deque:  insert & delete at BOTH ends
 *
 *   -> A deque can behave as a STACK (use only one end)
 *      or as a QUEUE (insert rear, delete front).
 *
 *   NAME TRAP:  deque ("deck") = this data structure
 *               dequeue ("dee-Q") = the remove operation of a queue
 *
 * ====================================================================
 *  2. FOUR OPERATIONS
 * ====================================================================
 *
 *   insert_rear    rear  = (rear + 1) % SIZE          forward
 *   delete_front   front = (front + 1) % SIZE         forward
 *   insert_front   front = (front - 1 + SIZE) % SIZE  BACKWARD  (new)
 *   delete_rear    rear  = (rear - 1 + SIZE) % SIZE   BACKWARD  (new)
 *
 *   insert_rear + delete_front = exactly the circular queue you know.
 *   The two NEW ones move a pointer BACKWARDS.
 *
 * ====================================================================
 *  3. WHY  (x - 1 + SIZE) % SIZE  AND NOT  (x - 1) % SIZE ?
 * ====================================================================
 *
 *   Going backward from box 0 should wrap to box 4 (SIZE-1).
 *     (0 - 1) % 5      = -1    <- in C, % keeps the sign -> bad index!
 *     (0 - 1 + 5) % 5  =  4    correct
 *   Adding SIZE first keeps the number positive. For other boxes
 *   it changes nothing:  (3 - 1 + 5) % 5 = 7 % 5 = 2  (same as 3-1)
 *
 *     current:   0  1  2  3  4
 *     backward:  4  0  1  2  3   <- only box 0 wraps
 *
 * ====================================================================
 *  4. CONDITIONS  (same as circular queue)
 * ====================================================================
 *
 *   EMPTY:  front == -1
 *   FULL:   (rear + 1) % SIZE == front
 *   First insert (either end):  front = rear = 0
 *   Last delete  (either end, front == rear):  front = rear = -1
 *
 * ====================================================================
 *  5. TYPES OF DEQUE  (asked often - 2/3 marks)
 * ====================================================================
 *
 *   INPUT-RESTRICTED deque:
 *     insert at ONE end only (rear),  delete at BOTH ends
 *     -> has: insert_rear, delete_front, delete_rear
 *
 *   OUTPUT-RESTRICTED deque:
 *     delete at ONE end only (front), insert at BOTH ends
 *     -> has: insert_front, insert_rear, delete_front
 *
 *   Trick to remember: the RESTRICTED word tells you which operation
 *   is limited to one end.
 *
 * ====================================================================
 *  6. USES
 * ====================================================================
 *   - Undo/redo (add new action at one end, drop oldest at the other)
 *   - Browser history
 *   - Palindrome checking (compare & remove from both ends)
 *   - A-Steal job scheduling (CPU threads take work from either end)
 *   - Sliding window maximum problems
 *
 * ====================================================================
 *  7. FULL COMPARISON TABLE
 * ====================================================================
 *
 *                 STACK     QUEUE      CIRCULAR Q    DEQUE
 *   insert at     top       rear       rear          front & rear
 *   delete at     top       front      front         front & rear
 *   order         LIFO      FIFO       FIFO          both possible
 *   space reuse   yes       NO         yes           yes
 */
