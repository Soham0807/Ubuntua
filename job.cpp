/*
A company receives multiple job requests, each with a priority value.
The manager wants to process the most important (highest priority) job first and also identify the least priority one for deferred execution.

Write a menu-driven C++ program using Max Heap and Min Heap to perform the following operations:

Insert a new job with its priority.

Find and display the highest and lowest priority jobs.

Delete the job with the highest priority.

Display all jobs in order of priority.

Also, analyze the time complexity of each operation (Insert, Delete, Find-Min/Find-Max).
*/


#include<iostream>
#include<queue>
#include<vector>

#define MAX 100

using namespace std;

struct Job{
    int id;
    int priority;
    Job() {}
    Job(int i, int p) : id(i), priority(p) {}
};

class JobHeap{
    Job maxHeap[MAX];
    Job minHeap[MAX];
    int size;

    public:
        JobHeap() : size(0) {}

        void insertJob(int id, int priority){
            if(size == MAX){
                cout<<"Heap is full\n";
                return;
            }

            Job newJob(id, priority);
            maxHeap[size] = newJob;
            minHeap[size] = newJob;
            size++;

            heapifyUpMax(size-1);
            heapifyUpMin(size-1);

            cout<<"job inserted successfully"<<endl;
        }

        void heapifyUpMax(int index){
            while(index > 0 && maxHeap[(index-1)/2].priority < maxHeap[index].priority){
                swap(maxHeap[index], maxHeap[(index-1)/2]);
                index = (index - 1)/2;
            }
        }

        void heapifyUpMin(int index){
            while(index > 0 && minHeap[(index-1)/2].priority > minHeap[index].priority){
                swap(minHeap[index], minHeap[(index-1)/2]);
                index = (index - 1)/2;
            }
        }

        void findHighLow(){
            if (size == 0){
                cout<<"No jobs available\n";
                return;
            }

            cout<<"Highest Priority Job -> ID: "<<maxHeap[0].id
                << ", Priority: "<<maxHeap[0].priority<<endl;
            cout<<"Lowest Priority Job -> ID: "<<minHeap[0].id
                << ", Priority: "<<minHeap[0].priority<<endl;
        }

        void deleteHighest(){
            if (size == 0){
                cout<<"No jobs to delete\n";
                return;
            }

            cout<<"deleting highest prority job"<<endl;
            cout<<"id: "<<maxHeap[0].id<<endl;
            cout<<"priority: "<<maxHeap[0].priority<<endl;

            maxHeap[0] = maxHeap[size-1];
            minHeap[0] = minHeap[size-1];
            size--;

            heapifyDownMax(0);
            heapifyDownMin(0);

        }

        void heapifyDownMax(int index){
            int largest = index;
            int left = 2*index + 1;
            int right = 2*index + 2;

            if (left < size && maxHeap[left].priority > maxHeap[largest].priority){
                largest = left;
            }
            if (right < size && maxHeap[right].priority > maxHeap[largest].priority){
                largest = right;
            }

            if (largest!= index){
                swap(maxHeap[index], maxHeap[largest]);
                heapifyDownMax(largest);
            }
        }

        void heapifyDownMin(int index){
            int smallest = index;
            int left = 2*index + 1;
            int right = 2*index + 2;

            if (left < size && minHeap[left].priority < minHeap[smallest].priority){
                smallest = left;
            }
            if (right < size && minHeap[right].priority < minHeap[smallest].priority){
                smallest = right;
            }

            if (smallest!= index){
                swap(maxHeap[index], maxHeap[smallest]);
                heapifyDownMin(smallest);
            }
        }

        void displayJobs() {
        if (size == 0) {
            cout << "No jobs available!\n";
            return;
        }
        cout << "Jobs by priority (high to low):\n";
        for (int i = 0; i < size; i++) {
            cout << "Job ID: " << maxHeap[i].id << ", Priority: " << maxHeap[i].priority << endl;
        }
    }
};

int main(){

    JobHeap heap;
    int choice, id, priority;

    do {
        cout << "\n--- Job Priority Menu ---\n";
        cout << "1. Insert new job\n";
        cout << "2. Find highest and lowest priority jobs\n";
        cout << "3. Delete job with highest priority\n";
        cout << "4. Display all jobs\n";
        cout << "5. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1:
            cout << "Enter Job ID: ";
            cin >> id;
            cout << "Enter Job Priority: ";
            cin >> priority;
            heap.insertJob(id, priority);
            break;
        case 2:
            heap.findHighLow();
            break;
        case 3:
            heap.deleteHighest();
            break;
        case 4:
            heap.displayJobs();
            break;
        case 5:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 5);


    return 0;
}