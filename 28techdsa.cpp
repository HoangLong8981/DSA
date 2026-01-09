#include<iostream>
#include<set>
#include<vector>
using namespace std;
#include<algorithm>
#include<map>
#include <unordered_set>
#include<unordered_map>
#include<cmath>
#include <iomanip>

using ll = long long;
/*Cho một số nguyên không âm N, hãy in ra dạng biểu diễn nhị phân của số N.*/
/*
n = 19
19/2 = 9 du 1
9/ 2 = 4 du 1 
4/2 = 2 du 0
2/2 = 1 du 0
1/2 = 0 du 1 
output = 10011
*/
void toBin(int n)
{
    if(n < 2 ) 
    {
        cout<<n;
        return;
    }
    toBin(n/2);
    cout<<n%2;

   
}

int main()
{
    int n;
    cin>>n;
    toBin(n);
  
}