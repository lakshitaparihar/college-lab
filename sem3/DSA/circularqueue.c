#include<stdio.h>
#define SIZE 5
int front=-1;
int rear=-1;
int queue[SIZE];

int isempty(){
    if (front==-1){
        return 1;
    }
    else{
        return 0;
    }
}

int isfull(){
    if ((rear+1)%SIZE==front){      // next box after rear is front
        return 1;
    }
    else{
        return 0;
    }
}

void enqueue(int element){
    if(isfull()){
        printf("queue overflow!\n");
    }
    else{
        if(isempty()){              // first element: both start at box 0
            front=0;
            rear=0;
        }
        else{
            rear=(rear+1)%SIZE;     // move forward, wrap 4 -> 0
        }
        queue[rear]=element;
    }
}

void dequeue(){
    if(isempty()){
        printf("queue underflow!\n");
    }
    else{
        if(front==rear){            // that was the LAST element
            front=-1;
            rear=-1;
        }
        else{
            front=(front+1)%SIZE;   // move forward, wrap 4 -> 0
        }
    }
}

void display(){
    if(isempty()){
        printf("queue is empty\n");
    }
    else{
        int i;
        for(i=front;i!=rear;i=(i+1)%SIZE){
            printf("%d ",queue[i]);
        }
        printf("%d\n",queue[rear]);    // loop stops BEFORE rear, so print it
    }
}

int main(void){
    // 1. empty queue
    display();
    dequeue();

    // 2. fill it, then one extra -> overflow
    enqueue(10);
    enqueue(20);
    enqueue(30);
    enqueue(40);
    enqueue(50);
    display();
    enqueue(99);

    // 3. free up boxes 0,1,2
    dequeue();
    dequeue();
    dequeue();
    display();

    // 4. THE POINT OF A CIRCULAR QUEUE: rear wraps 4 -> 0 -> 1 -> 2
    enqueue(60);
    enqueue(70);
    enqueue(80);
    display();
    enqueue(90);            // full again -> overflow

    // 5. empty it completely -> front & rear reset to -1
    dequeue();
    dequeue();
    dequeue();
    dequeue();
    dequeue();
    display();
    dequeue();

    return 0;
}



//STUDY NOTES:
/*
 * ====================================================================
 *  1. WHY A CIRCULAR QUEUE?
 * ====================================================================
 *
 *   Linear queue: rear only moves forward. Once rear == SIZE-1 it says
 *   "full" even if boxes at the start were freed by dequeue.
 *   Circular queue: box SIZE-1 connects back to box 0, so freed boxes
 *   get reused. No wasted space.
 *
 * ====================================================================
 *  2. THE ONE TRICK:  % SIZE
 * ====================================================================
 *
 *   next = (current + 1) % SIZE
 *
 *     current:  0  1  2  3  4
 *     next:     1  2  3  4  0   <- only the last one wraps
 *
 *   Used for BOTH pointers:
 *     enqueue -> rear  = (rear  + 1) % SIZE
 *     dequeue -> front = (front + 1) % SIZE
 *
 * ====================================================================
 *  3. THE CONDITIONS  (most asked in exams)
 * ====================================================================
 *
 *   EMPTY:  front == -1
 *   FULL:   (rear + 1) % SIZE == front
 *             "the next box after rear is already front's box"
 *             e.g. front=3, rear=2 -> (2+1)%5 = 3 = front -> FULL
 *
 *   Why not  front > rear  for empty (like linear queue)?
 *     After wrapping, front > rear is NORMAL:
 *       [60][70][80][40][50]   front=3, rear=2   -> FULL, not empty!
 *
 *   Why not  rear == SIZE-1  for full?
 *     rear can be at SIZE-1 with free boxes before front.
 *
 * ====================================================================
 *  4. THE TWO SPECIAL CASES
 * ====================================================================
 *
 *   enqueue into an EMPTY queue:  front = rear = 0
 *     (front is -1, so it has to join too - same idea as linear queue)
 *
 *   dequeue the LAST element (front == rear):  front = rear = -1
 *     Why reset? So that "front == -1" stays the ONE empty check.
 *     Without the reset, front would move one past rear, and in a
 *     ring that looks EXACTLY like the full condition -> confusion.
 *
 * ====================================================================
 *  5. display()
 * ====================================================================
 *
 *   Can't use  for(i=front; i<=rear; i++)  - when front=3, rear=1,
 *   3 <= 1 is false and NOTHING prints.
 *   Instead: walk from front using (i+1)%SIZE until i reaches rear,
 *   then print rear separately (the loop stops just before it).
 *
 * ====================================================================
 *  6. COUNT OF ELEMENTS  (sometimes asked)
 * ====================================================================
 *
 *   count = (rear - front + SIZE) % SIZE + 1      (when not empty)
 *     e.g. front=3, rear=1:  (1 - 3 + 5) % 5 + 1 = 3 + 1 = 4
 *          -> 40, 50, 60, 70  correct
 *
 * ====================================================================
 *  7. LINEAR vs CIRCULAR  (comparison table for exams)
 * ====================================================================
 *
 *                  LINEAR                 CIRCULAR
 *   move rear      rear + 1               (rear + 1) % SIZE
 *   move front     front + 1              (front + 1) % SIZE
 *   empty          front==-1 || front>rear   front == -1
 *   full           rear == SIZE-1         (rear+1) % SIZE == front
 *   freed space    wasted                 reused
 *
 * ====================================================================
 *  8. USES
 * ====================================================================
 *   - CPU scheduling (round robin: processes take turns in a loop)
 *   - Buffers: keyboard buffer, audio/video streaming, printer spool
 *   - Traffic light systems (cycles through states)
 */
