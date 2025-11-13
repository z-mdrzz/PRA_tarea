#include <iostream>
#include <fstream>
#include <vector>
#include <string>
#include <algorithm>
#include <map>

using namespace std;

int classifyHand(const string& hand) {
    map<char, int> counts;
    for (char card : hand) {
        counts[card]++;
    }
    
    vector<int> freq;
    for (auto& pair : counts) {
        freq.push_back(pair.second);
    }
    sort(freq.rbegin(), freq.rend());
    
    if (freq[0] == 5) return 7;
    if (freq[0] == 4) return 6;  
    if (freq[0] == 3 && freq[1] == 2) return 5;
    if (freq[0] == 3) return 4;
    if (freq[0] == 2 && freq[1] == 2) return 3;
    if (freq[0] == 2) return 2;
    return 1;
}

int cardStrength(char card) {
    switch(card) {
        case 'A': return 14;
        case 'K': return 13;
        case 'Q': return 12;
        case 'J': return 11;
        case 'T': return 10;
        default: return card - '0';
    }
}

bool compareHands(const pair<string, int>& a, const pair<string, int>& b) {
    int type1 = classifyHand(a.first);
    int type2 = classifyHand(b.first);
    
    if (type1 != type2) {
        return type1 < type2;
    }
    
    for (int i = 0; i < 5; i++) {
        int str1 = cardStrength(a.first[i]);
        int str2 = cardStrength(b.first[i]);
        if (str1 != str2) {
            return str1 < str2;
        }
    }
    return false;
}

long long calculateTotalWinnings(const string& filename) {
    ifstream file(filename);
    vector<pair<string, int>> hands;
    
    string hand;
    int bid;
    while (file >> hand >> bid) {
        hands.push_back({hand, bid});
    }
    file.close();
    
    sort(hands.begin(), hands.end(), compareHands);
    
    long long total = 0;
    for (size_t i = 0; i < hands.size(); i++) {
        total += hands[i].second * (i + 1);
    }
    
    return total;
}

int main() {
    long long totalWinnings = calculateTotalWinnings("input.txt");
    cout << "Ganancias totales: " << totalWinnings << endl;
    return 0;
}
