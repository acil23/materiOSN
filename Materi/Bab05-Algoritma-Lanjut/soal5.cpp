#include <bits/stdc++.h>
using namespace std;

// Activity Scheduler using Greedy Algorithms
class ActivityScheduler {
public:
    struct Activity {
        int id;
        int start_time;
        int end_time;
        int profit;
        string name;
        
        Activity(int i, int s, int e, int p, string n) 
            : id(i), start_time(s), end_time(e), profit(p), name(n) {}
        
        int duration() const { return end_time - start_time; }
        double profit_rate() const { return (double)profit / duration(); }
    };
    
public:
    // Problem 1: Classic Activity Selection (maximize count)
    vector<Activity> activitySelectionByCount(vector<Activity> activities) {
        cout << "\n=== ACTIVITY SELECTION BY COUNT ===" << endl;
        cout << "Goal: Maximize number of activities" << endl;
        cout << "Strategy: Sort by end time (Earliest Deadline First)" << endl;
        
        // Sort by end time
        sort(activities.begin(), activities.end(), 
             [](const Activity& a, const Activity& b) {
                 return a.end_time < b.end_time;
             });
        
        printActivities(activities, "Sorted by End Time");
        
        vector<Activity> selected;
        int last_end_time = -1;
        
        cout << "\nSelection Process:" << endl;
        cout << "Step | Activity | Start | End | Decision | Reason" << endl;
        cout << "-----|----------|-------|-----|----------|--------" << endl;
        
        for (int i = 0; i < activities.size(); i++) {
            cout << setw(4) << i+1 << " | " << setw(8) << activities[i].name 
                 << " | " << setw(5) << activities[i].start_time 
                 << " | " << setw(3) << activities[i].end_time << " | ";
            
            if (activities[i].start_time >= last_end_time) {
                selected.push_back(activities[i]);
                last_end_time = activities[i].end_time;
                cout << setw(8) << "SELECT" << " | No conflict" << endl;
            } else {
                cout << setw(8) << "SKIP" << " | Conflicts with previous" << endl;
            }
        }
        
        return selected;
    }
    
    // Problem 2: Activity Selection by Profit (maximize total profit)
    vector<Activity> activitySelectionByProfit(vector<Activity> activities) {
        cout << "\n=== ACTIVITY SELECTION BY PROFIT ===" << endl;
        cout << "Goal: Maximize total profit" << endl;
        cout << "Strategy: Sort by profit rate (profit/duration)" << endl;
        
        // Sort by profit rate (greedy heuristic)
        sort(activities.begin(), activities.end(),
             [](const Activity& a, const Activity& b) {
                 return a.profit_rate() > b.profit_rate();
             });
        
        printActivities(activities, "Sorted by Profit Rate");
        
        vector<Activity> selected;
        vector<bool> time_slot(24 * 60, false); // Assume 24-hour schedule in minutes
        
        cout << "\nSelection Process:" << endl;
        cout << "Step | Activity | Rate  | Start | End | Decision | Total Profit" << endl;
        cout << "-----|----------|-------|-------|-----|----------|-------------" << endl;
        
        int total_profit = 0;
        for (int i = 0; i < activities.size(); i++) {
            cout << setw(4) << i+1 << " | " << setw(8) << activities[i].name 
                 << " | " << setw(5) << fixed << setprecision(1) << activities[i].profit_rate()
                 << " | " << setw(5) << activities[i].start_time 
                 << " | " << setw(3) << activities[i].end_time << " | ";
            
            bool can_schedule = true;
            for (int t = activities[i].start_time; t < activities[i].end_time && can_schedule; t++) {
                if (t >= 0 && t < time_slot.size() && time_slot[t]) {
                    can_schedule = false;
                }
            }
            
            if (can_schedule) {
                selected.push_back(activities[i]);
                for (int t = activities[i].start_time; t < activities[i].end_time; t++) {
                    if (t >= 0 && t < time_slot.size()) {
                        time_slot[t] = true;
                    }
                }
                total_profit += activities[i].profit;
                cout << setw(8) << "SELECT" << " | " << setw(11) << total_profit << endl;
            } else {
                cout << setw(8) << "SKIP" << " | " << setw(11) << total_profit << endl;
            }
        }
        
        return selected;
    }
    
    // Problem 3: Fractional Knapsack (greedy approach)
    struct Item {
        int id;
        double weight;
        double value;
        string name;
        
        Item(int i, double w, double v, string n) : id(i), weight(w), value(v), name(n) {}
        double value_ratio() const { return value / weight; }
    };
    
    pair<double, vector<pair<Item, double>>> fractionalKnapsack(vector<Item> items, double capacity) {
        cout << "\n=== FRACTIONAL KNAPSACK ===" << endl;
        cout << "Capacity: " << capacity << " units" << endl;
        cout << "Strategy: Sort by value-to-weight ratio" << endl;
        
        // Sort by value-to-weight ratio
        sort(items.begin(), items.end(),
             [](const Item& a, const Item& b) {
                 return a.value_ratio() > b.value_ratio();
             });
        
        cout << "\nItems sorted by value/weight ratio:" << endl;
        cout << "Item | Name     | Weight | Value | Ratio" << endl;
        cout << "-----|----------|--------|-------|-------" << endl;
        for (const auto& item : items) {
            cout << setw(4) << item.id << " | " << setw(8) << item.name 
                 << " | " << setw(6) << item.weight 
                 << " | " << setw(5) << item.value 
                 << " | " << setw(5) << fixed << setprecision(2) << item.value_ratio() << endl;
        }
        
        vector<pair<Item, double>> selected;
        double total_value = 0.0;
        double remaining_capacity = capacity;
        
        cout << "\nSelection Process:" << endl;
        cout << "Step | Item | Weight | Value | Fraction | Added Value | Total Value | Remaining" << endl;
        cout << "-----|------|--------|-------|----------|-------------|-------------|----------" << endl;
        
        for (int i = 0; i < items.size() && remaining_capacity > 0; i++) {
            double fraction = min(1.0, remaining_capacity / items[i].weight);
            double added_value = fraction * items[i].value;
            
            selected.push_back({items[i], fraction});
            total_value += added_value;
            remaining_capacity -= fraction * items[i].weight;
            
            cout << setw(4) << i+1 << " | " << setw(4) << items[i].id 
                 << " | " << setw(6) << items[i].weight 
                 << " | " << setw(5) << items[i].value 
                 << " | " << setw(8) << fixed << setprecision(3) << fraction
                 << " | " << setw(11) << setprecision(2) << added_value
                 << " | " << setw(11) << total_value
                 << " | " << setw(9) << remaining_capacity << endl;
        }
        
        return {total_value, selected};
    }
    
    // Problem 4: Job Scheduling with Deadlines
    struct Job {
        int id;
        int deadline;
        int profit;
        string name;
        
        Job(int i, int d, int p, string n) : id(i), deadline(d), profit(p), name(n) {}
    };
    
    pair<vector<Job>, int> jobSchedulingWithDeadlines(vector<Job> jobs) {
        cout << "\n=== JOB SCHEDULING WITH DEADLINES ===" << endl;
        cout << "Strategy: Sort by profit (highest first)" << endl;
        
        // Sort by profit in descending order
        sort(jobs.begin(), jobs.end(),
             [](const Job& a, const Job& b) {
                 return a.profit > b.profit;
             });
        
        cout << "\nJobs sorted by profit:" << endl;
        cout << "Job | Name     | Deadline | Profit" << endl;
        cout << "----|----------|----------|--------" << endl;
        for (const auto& job : jobs) {
            cout << setw(3) << job.id << " | " << setw(8) << job.name 
                 << " | " << setw(8) << job.deadline 
                 << " | " << setw(6) << job.profit << endl;
        }
        
        // Find maximum deadline to determine schedule size
        int max_deadline = 0;
        for (const auto& job : jobs) {
            max_deadline = max(max_deadline, job.deadline);
        }
        
        vector<bool> time_slots(max_deadline + 1, false);
        vector<Job> scheduled;
        int total_profit = 0;
        
        cout << "\nScheduling Process:" << endl;
        cout << "Step | Job | Deadline | Profit | Slot | Decision | Total Profit" << endl;
        cout << "-----|-----|----------|--------|------|----------|-------------" << endl;
        
        for (int i = 0; i < jobs.size(); i++) {
            cout << setw(4) << i+1 << " | " << setw(3) << jobs[i].id
                 << " | " << setw(8) << jobs[i].deadline
                 << " | " << setw(6) << jobs[i].profit << " | ";
            
            // Find latest available slot before deadline
            int slot = -1;
            for (int t = min(max_deadline, jobs[i].deadline); t >= 1; t--) {
                if (!time_slots[t]) {
                    slot = t;
                    break;
                }
            }
            
            if (slot != -1) {
                time_slots[slot] = true;
                scheduled.push_back(jobs[i]);
                total_profit += jobs[i].profit;
                cout << setw(4) << slot << " | " << setw(8) << "SCHEDULE" 
                     << " | " << setw(11) << total_profit << endl;
            } else {
                cout << setw(4) << "-" << " | " << setw(8) << "REJECT" 
                     << " | " << setw(11) << total_profit << endl;
            }
        }
        
        return {scheduled, total_profit};
    }
    
    // Problem 5: Huffman Coding (optimal prefix codes)
    struct HuffmanNode {
        char character;
        int frequency;
        shared_ptr<HuffmanNode> left;
        shared_ptr<HuffmanNode> right;
        
        HuffmanNode(char c, int f) : character(c), frequency(f), left(nullptr), right(nullptr) {}
        HuffmanNode(int f) : character('\0'), frequency(f), left(nullptr), right(nullptr) {}
        
        bool isLeaf() const { return left == nullptr && right == nullptr; }
    };
    
    struct HuffmanComparator {
        bool operator()(const shared_ptr<HuffmanNode>& a, const shared_ptr<HuffmanNode>& b) {
            return a->frequency > b->frequency; // Min heap
        }
    };
    
    map<char, string> huffmanCoding(const string& text) {
        cout << "\n=== HUFFMAN CODING ===" << endl;
        cout << "Text: \"" << text << "\"" << endl;
        
        // Count frequency of each character
        map<char, int> freq;
        for (char c : text) {
            freq[c]++;
        }
        
        cout << "\nCharacter frequencies:" << endl;
        cout << "Char | Frequency" << endl;
        cout << "-----|----------" << endl;
        for (const auto& p : freq) {
            cout << setw(4) << p.first << " | " << setw(9) << p.second << endl;
        }
        
        // Build Huffman tree using priority queue
        priority_queue<shared_ptr<HuffmanNode>, vector<shared_ptr<HuffmanNode>>, HuffmanComparator> pq;
        
        for (const auto& p : freq) {
            pq.push(make_shared<HuffmanNode>(p.first, p.second));
        }
        
        cout << "\nHuffman tree construction:" << endl;
        cout << "Step | Merge | Freq1 | Freq2 | New Freq | Queue Size" << endl;
        cout << "-----|-------|-------|-------|----------|------------" << endl;
        
        int step = 1;
        while (pq.size() > 1) {
            auto node1 = pq.top(); pq.pop();
            auto node2 = pq.top(); pq.pop();
            
            auto merged = make_shared<HuffmanNode>(node1->frequency + node2->frequency);
            merged->left = node1;
            merged->right = node2;
            
            cout << setw(4) << step++ << " | " << setw(5) << "Merge"
                 << " | " << setw(5) << node1->frequency
                 << " | " << setw(5) << node2->frequency
                 << " | " << setw(8) << merged->frequency
                 << " | " << setw(10) << pq.size() + 1 << endl;
            
            pq.push(merged);
        }
        
        // Generate codes
        map<char, string> codes;
        if (!pq.empty()) {
            generateHuffmanCodes(pq.top(), "", codes);
        }
        
        cout << "\nHuffman codes:" << endl;
        cout << "Char | Code     | Frequency | Bits Saved" << endl;
        cout << "-----|----------|-----------|------------" << endl;
        
        int original_bits = text.length() * 8; // ASCII encoding
        int compressed_bits = 0;
        
        for (const auto& p : codes) {
            int char_bits = freq[p.first] * p.second.length();
            compressed_bits += char_bits;
            int saved_bits = freq[p.first] * 8 - char_bits;
            
            cout << setw(4) << p.first << " | " << setw(8) << p.second
                 << " | " << setw(9) << freq[p.first]
                 << " | " << setw(10) << saved_bits << endl;
        }
        
        cout << "\nCompression statistics:" << endl;
        cout << "Original size: " << original_bits << " bits" << endl;
        cout << "Compressed size: " << compressed_bits << " bits" << endl;
        cout << "Compression ratio: " << fixed << setprecision(1) 
             << (double)compressed_bits / original_bits * 100 << "%" << endl;
        cout << "Space saved: " << original_bits - compressed_bits << " bits" << endl;
        
        return codes;
    }
    
    void generateHuffmanCodes(shared_ptr<HuffmanNode> node, string code, map<char, string>& codes) {
        if (node->isLeaf()) {
            codes[node->character] = code.empty() ? "0" : code;
            return;
        }
        
        if (node->left) generateHuffmanCodes(node->left, code + "0", codes);
        if (node->right) generateHuffmanCodes(node->right, code + "1", codes);
    }
    
    void printActivities(const vector<Activity>& activities, const string& title) {
        cout << "\n" << title << ":" << endl;
        cout << "ID | Name     | Start | End | Duration | Profit | Rate" << endl;
        cout << "---|----------|-------|-----|----------|--------|------" << endl;
        
        for (const auto& activity : activities) {
            cout << setw(2) << activity.id << " | " << setw(8) << activity.name
                 << " | " << setw(5) << activity.start_time
                 << " | " << setw(3) << activity.end_time
                 << " | " << setw(8) << activity.duration()
                 << " | " << setw(6) << activity.profit
                 << " | " << setw(4) << fixed << setprecision(1) << activity.profit_rate() << endl;
        }
    }
    
    void printScheduleSummary(const vector<Activity>& selected, const string& method) {
        cout << "\n=== SCHEDULE SUMMARY (" << method << ") ===" << endl;
        cout << "Total activities selected: " << selected.size() << endl;
        
        int total_profit = 0;
        int total_duration = 0;
        cout << "\nSelected activities:" << endl;
        cout << "Activity | Start | End | Duration | Profit" << endl;
        cout << "---------|-------|-----|----------|--------" << endl;
        
        for (const auto& activity : selected) {
            cout << setw(8) << activity.name
                 << " | " << setw(5) << activity.start_time
                 << " | " << setw(3) << activity.end_time
                 << " | " << setw(8) << activity.duration()
                 << " | " << setw(6) << activity.profit << endl;
            total_profit += activity.profit;
            total_duration += activity.duration();
        }
        
        cout << "\nTotals: Duration=" << total_duration << ", Profit=" << total_profit << endl;
        if (selected.size() > 0) {
            cout << "Average profit per activity: " << fixed << setprecision(1) 
                 << (double)total_profit / selected.size() << endl;
            cout << "Average profit rate: " << (double)total_profit / total_duration << endl;
        }
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    ActivityScheduler scheduler;
    
    int choice;
    while (true) {
        cout << "\n=== ACTIVITY SCHEDULER (GREEDY ALGORITHMS) ===" << endl;
        cout << "1. Activity Selection (Maximize Count)" << endl;
        cout << "2. Activity Selection (Maximize Profit)" << endl;
        cout << "3. Fractional Knapsack Problem" << endl;
        cout << "4. Job Scheduling with Deadlines" << endl;
        cout << "5. Huffman Coding (Optimal Compression)" << endl;
        cout << "6. Compare Greedy Strategies" << endl;
        cout << "7. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                int n;
                cout << "Masukkan jumlah aktivitas: ";
                cin >> n;
                
                vector<ActivityScheduler::Activity> activities;
                cout << "Masukkan aktivitas (start_time end_time profit name):" << endl;
                for (int i = 0; i < n; i++) {
                    int start, end, profit;
                    string name;
                    cin >> start >> end >> profit >> name;
                    activities.push_back(ActivityScheduler::Activity(i, start, end, profit, name));
                }
                
                vector<ActivityScheduler::Activity> selected = scheduler.activitySelectionByCount(activities);
                scheduler.printScheduleSummary(selected, "MAXIMIZE COUNT");
                break;
            }
            
            case 2: {
                int n;
                cout << "Masukkan jumlah aktivitas: ";
                cin >> n;
                
                vector<ActivityScheduler::Activity> activities;
                cout << "Masukkan aktivitas (start_time end_time profit name):" << endl;
                for (int i = 0; i < n; i++) {
                    int start, end, profit;
                    string name;
                    cin >> start >> end >> profit >> name;
                    activities.push_back(ActivityScheduler::Activity(i, start, end, profit, name));
                }
                
                vector<ActivityScheduler::Activity> selected = scheduler.activitySelectionByProfit(activities);
                scheduler.printScheduleSummary(selected, "MAXIMIZE PROFIT");
                break;
            }
            
            case 3: {
                int n;
                double capacity;
                cout << "Masukkan jumlah item: ";
                cin >> n;
                cout << "Masukkan kapasitas knapsack: ";
                cin >> capacity;
                
                vector<ActivityScheduler::Item> items;
                cout << "Masukkan item (weight value name):" << endl;
                for (int i = 0; i < n; i++) {
                    double weight, value;
                    string name;
                    cin >> weight >> value >> name;
                    items.push_back(ActivityScheduler::Item(i, weight, value, name));
                }
                
                auto [total_value, selected] = scheduler.fractionalKnapsack(items, capacity);
                
                cout << "\n=== FRACTIONAL KNAPSACK RESULT ===" << endl;
                cout << "Maximum value: " << fixed << setprecision(2) << total_value << endl;
                cout << "\nSelected items:" << endl;
                cout << "Item | Name     | Fraction | Weight Used | Value Gained" << endl;
                cout << "-----|----------|----------|-------------|-------------" << endl;
                
                for (const auto& selection : selected) {
                    double weight_used = selection.second * selection.first.weight;
                    double value_gained = selection.second * selection.first.value;
                    cout << setw(4) << selection.first.id << " | " << setw(8) << selection.first.name
                         << " | " << setw(8) << setprecision(3) << selection.second
                         << " | " << setw(11) << setprecision(2) << weight_used
                         << " | " << setw(11) << value_gained << endl;
                }
                break;
            }
            
            case 4: {
                int n;
                cout << "Masukkan jumlah job: ";
                cin >> n;
                
                vector<ActivityScheduler::Job> jobs;
                cout << "Masukkan job (deadline profit name):" << endl;
                for (int i = 0; i < n; i++) {
                    int deadline, profit;
                    string name;
                    cin >> deadline >> profit >> name;
                    jobs.push_back(ActivityScheduler::Job(i, deadline, profit, name));
                }
                
                auto [scheduled, total_profit] = scheduler.jobSchedulingWithDeadlines(jobs);
                
                cout << "\n=== JOB SCHEDULING RESULT ===" << endl;
                cout << "Total jobs scheduled: " << scheduled.size() << endl;
                cout << "Total profit: " << total_profit << endl;
                
                cout << "\nScheduled jobs:" << endl;
                cout << "Job | Name     | Deadline | Profit" << endl;
                cout << "----|----------|----------|--------" << endl;
                for (const auto& job : scheduled) {
                    cout << setw(3) << job.id << " | " << setw(8) << job.name
                         << " | " << setw(8) << job.deadline
                         << " | " << setw(6) << job.profit << endl;
                }
                break;
            }
            
            case 5: {
                string text;
                cout << "Masukkan teks untuk dikompres: ";
                cin.ignore();
                getline(cin, text);
                
                if (text.empty()) {
                    cout << "Teks tidak boleh kosong!" << endl;
                    break;
                }
                
                map<char, string> codes = scheduler.huffmanCoding(text);
                
                cout << "\nEncoded text:" << endl;
                string encoded = "";
                for (char c : text) {
                    encoded += codes[c] + " ";
                }
                cout << encoded << endl;
                break;
            }
            
            case 6: {
                cout << "\n=== GREEDY ALGORITHM COMPARISON ===" << endl;
                
                // Sample activities for comparison
                vector<ActivityScheduler::Activity> activities = {
                    ActivityScheduler::Activity(0, 1, 3, 20, "A1"),
                    ActivityScheduler::Activity(1, 2, 5, 30, "A2"),
                    ActivityScheduler::Activity(2, 4, 6, 15, "A3"),
                    ActivityScheduler::Activity(3, 6, 8, 10, "A4"),
                    ActivityScheduler::Activity(4, 7, 9, 25, "A5")
                };
                
                scheduler.printActivities(activities, "Sample Activities");
                
                // Compare strategies
                auto selected_count = scheduler.activitySelectionByCount(activities);
                auto selected_profit = scheduler.activitySelectionByProfit(activities);
                
                cout << "\n=== STRATEGY COMPARISON ===" << endl;
                cout << "Maximize Count Strategy:" << endl;
                cout << "  Activities selected: " << selected_count.size() << endl;
                int count_profit = 0;
                for (const auto& a : selected_count) count_profit += a.profit;
                cout << "  Total profit: " << count_profit << endl;
                
                cout << "\nMaximize Profit Strategy:" << endl;
                cout << "  Activities selected: " << selected_profit.size() << endl;
                int profit_total = 0;
                for (const auto& a : selected_profit) profit_total += a.profit;
                cout << "  Total profit: " << profit_total << endl;
                
                cout << "\nKey Insights:" << endl;
                cout << "1. Greedy algorithms make locally optimal choices" << endl;
                cout << "2. Different greedy strategies can yield different results" << endl;
                cout << "3. The choice of greedy criterion affects the outcome" << endl;
                cout << "4. Greedy doesn't always guarantee global optimum" << endl;
                break;
            }
            
            case 7:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}