#include <iostream>
#include <string>
using namespace std;

int main() {
    string lhs, rhs1, rhs2;

    cout<<"Enter LHS non-terminal: ";
    cin>>lhs;

    cout<<"Enter first production: ";
    cin>>rhs1;

    cout<<"Enter second production: ";
    cin>>rhs2;

    if(rhs1[0]==lhs[0]) {
        cout<<"\nLeft Recursion detected\n";
        cout<<lhs<<" -> "<<rhs2<<lhs<<"\n";
        cout<<lhs<<"' -> "<<rhs1.substr(1)<<lhs<<"' | e\n";
    }
    else {
        cout<<"\nNo Left Recursion\n";
    }

    if(rhs1[0]==rhs2[0]) {
        cout<<"\nLeft Factoring:\n";
        cout<<lhs<<" -> "<<rhs1[0]<<lhs<<"'\n";
        cout<<lhs<<"' -> "<<rhs1.substr(1)<<" | "<<rhs2.substr(1)<<endl;
    }

    return 0;
}
