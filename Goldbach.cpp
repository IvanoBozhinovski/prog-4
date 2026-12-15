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
    int T;
    cin>>T;
    while(T--)
    {
        int n;
        cin>>n;
        for(int p=2;p*2<=n;p++)
        {
            if(isprime(p))
            {
                if(isprime(n-p))
                {
                    cout<<n<<" = "<<p<<" + "<<n-p<<endl;
                    goto end;
                }
            }
        }
        cout<<-1<<endl;
        end:
    }
}