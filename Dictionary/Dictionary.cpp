#include <iostream>
#include <fstream>
#include <string>
#include <vector>
#include <map>
#include <random>
#include <set>
#include <windows.h>
using namespace std;

struct TrieNode
{
    vector<TrieNode*> children;
    bool end;
    u8string c;
    static map<u8string,int> alphabet;
    static void setalphabet(map<u8string,int>&m)
    {
        alphabet=m;
    }
    static int size()
    {
        return alphabet.size();
    }

    TrieNode()
    {
        end=false;
        for(int i=0;i<size();i++)
        {
            children.push_back(nullptr);
        }
        c='#';
    }
    ~TrieNode()
    {
        for(auto p:children) delete p;
    }
    void put(u8string& w,int i)
    {
        if(i>=w.length())
        {
            end=true;
            return;
        }
        int idx=alphabet[w.substr(i, 2)];
        if(children[idx]==nullptr)
        {
            children[idx]=new TrieNode();
        }
        children[idx]->c=w.substr(i, 2);
        children[idx]->put(w,i+2);
    }
    vector<u8string> get()//site zborovi pod ova teme
    {
        vector<u8string> r;
        if(end)
        {
            r.push_back(u8"");
        }
        for(int i=0;i<size();i++)
        {
            if(children[i])
            {
                vector<u8string> v=children[i]->get();
                for(auto& u:v)
                {
                    u8string w=children[i]->c+u;
                    r.push_back(w);
                }
            }
        }
        return r;
    }
    void print(ofstream &out,u8string &s,int j=0)
    {
        if(j>=s.size())
        {

            vector<u8string> v=get();
            for(auto &u:v)
            {
                out.write(reinterpret_cast<const char*>(s.data()),static_cast<streamsize>(s.size()));
                out.write(reinterpret_cast<const char*>(u.data()),static_cast<streamsize>(u.size()));
                out<<'\n';
            }
        }
        else
        {
            int idx=alphabet[s.substr(j, 2)];
            if(children[idx]==nullptr)return;
            children[idx]->print(out,s,j+2);
        }
    }
};

map<u8string, int> TrieNode::alphabet;

struct Trie
{
    TrieNode* root;
    Trie(vector<u8string>& dict)
    {
        root=new TrieNode();
        for(auto& w:dict)
        {
            root->put(w,0);
        }
    }
    ~Trie()
    {
        delete root;
    }
    void search(ofstream& out,u8string& s)
    {
        root->print(out,s);
    }
};



int main()
{
    SetConsoleCP(CP_UTF8);
    SetConsoleOutputCP(CP_UTF8);
    u8string s;
    ofstream out("dictionary.txt",ios::binary);

    map<u8string, int> kirilica;
    u8string alphabet=u8"абвгдѓежзѕијклљмнњопрстќуфхцчџш";
    vector<u8string> dict;
    for(int i=0;i<31;i++) kirilica[alphabet.substr(2 * i, 2)] = i;
    TrieNode::setalphabet(kirilica);
    string st;
    ifstream in("mk_MK.dic");
    random_device rd;
    mt19937 gen(78);
    uniform_int_distribution<int> dist(1, 261460);
    set<int> lines;
    for (int i = 0; i < 5000; i++)
    {
        int x;
        while(true)
        {
            x=dist(gen);
            if(lines.find(x)==lines.end())break;
        }
        lines.insert(x);
    }
    int cnt=0;
    while(getline(in,st))
    {
        cnt++;
        s.assign(st.begin(),st.end());
        if(lines.find(cnt)!=lines.end())dict.push_back(s);
    }
    for(auto& s:dict)
    {
        out.write(reinterpret_cast<const char*>(s.data()),static_cast<streamsize>(s.size()));
        out<<endl;
    }
    Trie T(dict);
    in.close();
    while(getline(cin,st))
    {
        s.assign(st.begin(),st.end());
        T.search(out,s);
        out.flush();
    }

}