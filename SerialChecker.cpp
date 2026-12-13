#include <iostream>
#include <vector>
#include <string>
#include <map>
#include <tuple>
using namespace std;

bool dfs(int curr, map<int,vector<int>>& adj_list,vector<bool>& visited, vector<bool>& seen_on_curr_path){
    visited[curr] = true;
    seen_on_curr_path[curr] = true;
    for(int next : adj_list[curr]){
        if (seen_on_curr_path[next]) return true;
        if (!visited[next] && dfs(next, adj_list, visited, seen_on_curr_path)) return true;
    }
    seen_on_curr_path[curr] = false;
    return false;
}

int is_cyclic(map<int,vector<int>>& adj_list,int n){
    vector<bool> visited(n+1,false);
    vector<bool> seen_on_curr_path(n+1,false);
    for (int i = 1; i <= n; i++) {
        if (!visited[i] && dfs(i, adj_list, visited, seen_on_curr_path)) return true;
        }
    return false;
}


map<int,vector<int>> build_graph(map<int,vector<tuple<int,string,string>>>& transactions){
    map<int,vector<int>> adj_list;
    vector<tuple<int,string,string>> hist;
    for (const auto& [time_stamp, ops] : transactions) {
        for (const auto& op : ops) {
            for (tuple<int,string,string> prev_op: hist){
                if(get<0>(prev_op)!=get<0>(op) && (get<2>(prev_op)==get<2>(op)) && (get<1>(prev_op)=="WRITE" || get<1>(op)=="WRITE")){
                    adj_list[get<0>(prev_op)].push_back(get<0>(op));
                }
            }
            hist.push_back(op); 
        }
    }
    return adj_list;
} 

map<int,vector<tuple<int,string,string>>> build_trans_table(int& vertex_cnt){
    map<int,vector<tuple<int,string,string>>> transactions;
    string line;
    int vertex = 0;
    while (getline(cin, line)) {
         if (line.rfind("\xEF\xBB\xBF", 0) == 0) line.erase(0, 3);   // BOM
            line.erase(line.find_last_not_of(" \t\r") + 1);            // trailing
            line.erase(0, line.find_first_not_of(" \t"));              // leading

    if (line.empty()) continue;
        if (line=="T"){
            vertex++;
            vertex_cnt++;
        }
        else{
            size_t comma = line.find(',');
            size_t open = line.find('(', comma);
            size_t close = line.find(')', open);

            int time = stoi(line.substr(0, comma));
            string op = line.substr(comma + 1, open - comma - 1);
            string item = line.substr(open + 1, close - open - 1); //e.g {(T)1,WRITE,A}
            transactions[time].push_back({vertex, op, item});
        }
    }
    return transactions;

}
int main(){
    int vertex_cnt = 0;
    auto transactions = build_trans_table(vertex_cnt);
    auto adj_list = build_graph(transactions);
    cout << (is_cyclic(adj_list, vertex_cnt) ? 0 : 1);    
    return 0;
}