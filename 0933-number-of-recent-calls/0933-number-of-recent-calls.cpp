class RecentCounter {
public:
    queue<int> q;
    RecentCounter() {
        
    }
    
    int ping(int t) {
        while (q.size()) {
            auto x = q.front();
            if (x < t-3000) q.pop();
            else break;
        }
        q.push(t);
        return q.size();
    }
};