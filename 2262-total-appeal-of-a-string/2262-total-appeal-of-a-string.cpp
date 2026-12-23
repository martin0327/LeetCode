using ll = long long;      
using vi = vector<ll>;
using vvi = vector<vi>;
class Solution {
public:
    long long appealSum(string s) {
        ll n = s.size();
        vvi a(26);
        for (ll i=0; i<n; i++) {    
            ll x = s[i] - 'a';    
            a[x].push_back(i);
        }  
        ll ans = 0;
        for (ll i=0; i<26; i++) {    
            if (a[i].empty()) continue;    
            a[i].push_back(n);    
            ans += n*(n+1) / 2;
            for (ll j=0; j<a[i].size(); j++) {      
                ll cnt;
                if (j==0) cnt = a[i][j];
                else cnt = a[i][j] - a[i][j-1] - 1;
                ans -= cnt*(cnt+1)/2;
            }
        }
        return ans;
    }
};