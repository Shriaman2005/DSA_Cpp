#include <iostream>
#include <stack>
#include <vector>
using namespace std;

int main()
{
    vector<int> arr = {6,8,0,1,3};
    vector<int> ans;
    stack<int> s;

    for (int i = 0; i < arr.size(); i++)
    {
        while (s.size()>0 && s.top()>=arr[i])
        {
            s.pop();
        }

        if(s.empty()) ans.push_back(-1);
        else  ans.push_back(s.top());
        s.push(arr[i]);
    }

    for(int it: ans) cout<<it<<" ";
    return 0;
}