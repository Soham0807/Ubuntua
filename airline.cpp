/*   
Different airlines share partnerships with each other allowing code-sharing flights.
If Airline A has a partnership with Airline B, there is an edge between them.
The edge weight can represent the number of shared routes or partnership strength.

Write a C++ program to represent this network using Adjacency Matrix and Adjacency List.

The program should:

Check if two airlines have a partnership.

Display all airlines connected to a given airline.
*/



#include<iostream>
#include<vector>
#include<string>

using namespace std;

class AirlineGraph{
    int n;
    vector<string> names;
    vector<vector<int>> adjMatrix;
    vector<vector<int>> adjList;

    public:
        AirlineGraph(int n){
            this->n = n;
            names.resize(n);
            adjMatrix.assign(n, vector<int>(n, 0));
            adjList.assign(n, vector<int>());
        }

        void addAirlines(){
            cout<<"\nEnter airline names:\n";
            for(int i=0;i<n;i++){
                cout<<"Airline "<<i<<": ";
                cin>>names[i];
            }
        }

        void addPartnership(int a , int b, int weight = 1){
            if(a>=0 && a<=n && b>=0 && b<n){
                adjMatrix[a][b] = weight;
                adjMatrix[b][a] = weight;
                adjList[a].push_back(b);
                adjList[b].push_back(a);
            }
            else{
                cout<<"Invalid airline index!\n";
            }
        }

        void displayAdjMatrix(){
            cout<<"\nAdjacency Matrix:\n";
            cout<<"   ";
            for(auto &name:names) cout<< name<<" ";
            cout<<endl;
            for(int i=0;i<n;i++){
                cout<<names[i]<<" ";
                for(int j=0;j<n;j++){
                    cout<<" "<<adjMatrix[i][j];
                }
                cout<<endl;
            }
        }

        void displayAdjList() {
        cout << "\nAdjacency List:\n";
        for (int i = 0; i < n; i++) {
            cout << names[i] << " -> ";
            for (int j : adjList[i]) {
                cout << names[j] << " ";
            }
            cout << endl;
        }
    }

        void checkPartnership(string a, string b){
            int ai = findIndex(a), bi = findIndex(b);
            if(ai == -1 || bi == -1){
                cout<<"Invalid airline name!\n";
                return;
            }

            if (adjMatrix[ai][bi] > 0)
            cout << "✅ " << a << " and " << b << " have a partnership.\n";
        else
            cout << "❌ " << a << " and " << b << " do NOT have a partnership.\n";
        }

        void showConnections(string a){
            int ai = findIndex(a);
            if (ai == -1){
                cout<<"Invalid airline name!\n";
                return;
            }

            cout<<"\nAirline connected to "<<a<<":\n";
            for(int j : adjList[ai]){
                cout<<" - "<<names[j]<<endl;
            }
        }

    
        int findIndex(string name){
            for(int i=0;i<n;i++){
                if(names[i] == name) return i;
            }

            return -1;
        }
};

int main(){

    int n, choice;
    cout << "Enter number of airlines: ";
    cin >> n;

    AirlineGraph graph(n);
    graph.addAirlines();

    do {
        cout << "\n--- Airline Partnership Menu ---\n";
        cout << "1. Add partnership\n";
        cout << "2. Check partnership between two airlines\n";
        cout << "3. Display all connected airlines for a given airline\n";
        cout << "4. Show adjacency matrix\n";
        cout << "5. Show adjacency list\n";
        cout << "6. Exit\n";
        cout << "Enter your choice: ";
        cin >> choice;

        switch (choice) {
        case 1: {
            string a, b;
            cout << "Enter two airlines to connect: ";
            cin >> a >> b;
            graph.addPartnership(graph.findIndex(a), graph.findIndex(b));
            break;
        }
        case 2: {
            string a, b;
            cout << "Enter two airlines to check partnership: ";
            cin >> a >> b;
            graph.checkPartnership(a, b);
            break;
        }
        case 3: {
            string a;
            cout << "Enter airline name: ";
            cin >> a;
            graph.showConnections(a);
            break;
        }
        case 4:
            graph.displayAdjMatrix();
            break;
        case 5:
            graph.displayAdjList();
            break;
        case 6:
            cout << "Exiting...\n";
            break;
        default:
            cout << "Invalid choice!\n";
        }
    } while (choice != 6);


    return 0;
}