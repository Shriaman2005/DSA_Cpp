#include <iostream>
#include <string>
using namespace std;

int main()
{
    //EXAMPLE FOR CHAR 
    char n[] = "Aman Shrivastava";
    cout << "Enter char array:- "; //input lene pe ye overwrite kardeta hai
    cin.getline(n,10);
    
    for(char ite: n)
    {
        cout<< ite << " ";
    }
    cout<< endl;
    
    //EXAMPLE FOR STRING
    string intro;
    cout << "Enter a String:- ";
    getline(cin,intro);
    cout<< intro<< endl;
    
    //String Finding...
    cout<< intro.find("aman")<<endl;//this function gives the starting position of finding target

    //String Erase
    intro.erase(intro.size()-3,3);
    cout<< "output after erasing:- "<<intro<<endl;

    cout<< intro.find("aman")<<endl;
    return 0;
}