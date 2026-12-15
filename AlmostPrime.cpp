#include <cstring>
#include <iostream>
using namespace std;

bool isprime(int n)
{
    if(n<=1)return false;
    for(int i=2;i*i<=n;i++)
    {
        if(n%i==0)return false;
    }
    return true;
}

int main()
{
    int cnt[3001];
    memset(cnt,0,sizeof(cnt));
    for(int i=2;i<=3000;i++)
    {
        if(isprime(i))
        {
            for(int j=i;j<=3000;j+=i)cnt[j]++;
        }
    }
    int n;
    cin>>n;
    int ans=0;
    for(int i=1;i<=n;i++)
    {
        if(cnt[i]==2)ans++;
    }
    cout<<ans<<endl;
}