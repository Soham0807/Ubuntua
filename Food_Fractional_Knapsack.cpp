/*
A relief organization needs to distribute food packages to flood-affected areas using a limited-capacity truck.

Each package type has a weight and a benefit score (importance).

Write a C++ program to select the combination of packages that maximizes total benefit using the Fractional Knapsack greedy method.

Display:

Each package selected and its fraction

Total benefit obtained

Total truck weight used
*/

#include<iostream>
using namespace std;


int main(){

    int n;
    cout<<"enter the number of packages:";
    cin>>n;

    float weight[20], benefit[20], ratio[20];
    cout<<"Enter weight and benefit for each package:\n";
    for(int i=0;i<n;i++){
        cout<<"Package "<<i+1<<": ";
        cin>>weight[i]>>benefit[i];
        ratio[i] = benefit[i]/weight[i];
    }

    float capacity;
    cout<<"Enter truck capacity: ";
    cin>>capacity;


    for(int i=0;i<n-1;i++){
        for(int j=i+1;j<n;j++){
            if(ratio[i]<ratio[j]){
                swap(ratio[i], ratio[j]);
                swap(weight[i], weight[j]);
                swap(benefit[i], benefit[j]);

            }
        }
    }

    float totalBenefit = 0, totalWeight = 0;

    cout << "\nSelected packages:\n";
    cout << "Package\tFraction taken\n";


    for(int i=0;i<n;i++){
        if(totalWeight + weight[i] <= capacity){
            totalWeight += weight[i];
            totalBenefit += benefit[i];
            cout<<i+1<<"\t"<<"1.0"<<endl;
        }
        else{
            float remain = capacity - totalWeight;
            float fraction = remain / weight[i];

            totalBenefit+=benefit[i]*fraction;
            totalWeight+=weight[i]*fraction;

            cout<<i+1 <<"\t"<<fraction<<endl;
            break;
        }
    }

    cout << "\nTotal benefit obtained: " << totalBenefit << endl;
    cout << "Total truck weight used: " << totalWeight << endl;

    return 0;
}