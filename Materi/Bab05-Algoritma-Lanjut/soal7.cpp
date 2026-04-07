#include <bits/stdc++.h>
using namespace std;

// Expression Evaluator using advanced stack and queue operations
class ExpressionEvaluator {
private:
    bool isOperator(char c) {
        return c == '+' || c == '-' || c == '*' || c == '/' || c == '^' || c == '%';
    }
    
    bool isOpeningBracket(char c) {
        return c == '(' || c == '[' || c == '{';
    }
    
    bool isClosingBracket(char c) {
        return c == ')' || c == ']' || c == '}';
    }
    
    bool isMatchingPair(char opening, char closing) {
        return (opening == '(' && closing == ')') ||
               (opening == '[' && closing == ']') ||
               (opening == '{' && closing == '}');
    }
    
    int getPrecedence(char op) {
        switch (op) {
            case '+':
            case '-': return 1;
            case '*':
            case '/':
            case '%': return 2;
            case '^': return 3;
            default: return 0;
        }
    }
    
    bool isRightAssociative(char op) {
        return op == '^';
    }
    
    double applyOperation(double a, double b, char op) {
        switch (op) {
            case '+': return a + b;
            case '-': return a - b;
            case '*': return a * b;
            case '/': 
                if (b == 0) {
                    throw runtime_error("Division by zero!");
                }
                return a / b;
            case '%': 
                if (b == 0) {
                    throw runtime_error("Modulo by zero!");
                }
                return fmod(a, b);
            case '^': return pow(a, b);
            default: throw runtime_error("Unknown operator!");
        }
    }
    
public:
    // Problem 1: Balanced Parentheses Checker
    pair<bool, string> checkBalancedParentheses(const string& expression) {
        cout << "\n=== BALANCED PARENTHESES CHECKER ===" << endl;
        cout << "Expression: " << expression << endl;
        
        stack<pair<char, int>> brackets;
        
        cout << "\nStep-by-step analysis:" << endl;
        cout << "Pos | Char | Stack State | Action" << endl;
        cout << "----|------|-------------|--------" << endl;
        
        for (int i = 0; i < expression.length(); i++) {
            char c = expression[i];
            
            cout << setw(3) << i << " | " << setw(4) << c << " | ";
            
            // Print current stack state
            stack<pair<char, int>> temp = brackets;
            vector<char> stack_chars;
            while (!temp.empty()) {
                stack_chars.push_back(temp.top().first);
                temp.pop();
            }
            reverse(stack_chars.begin(), stack_chars.end());
            
            string stack_str = "";
            for (char ch : stack_chars) {
                stack_str += ch;
            }
            cout << setw(11) << (stack_str.empty() ? "empty" : stack_str) << " | ";
            
            if (isOpeningBracket(c)) {
                brackets.push({c, i});
                cout << "Push " << c << endl;
            }
            else if (isClosingBracket(c)) {
                if (brackets.empty()) {
                    cout << "ERROR: No matching opening bracket" << endl;
                    return {false, "Unmatched closing bracket '" + string(1, c) + "' at position " + to_string(i)};
                }
                
                char opening = brackets.top().first;
                int opening_pos = brackets.top().second;
                
                if (isMatchingPair(opening, c)) {
                    brackets.pop();
                    cout << "Match " << opening << c << endl;
                } else {
                    cout << "ERROR: Mismatched brackets" << endl;
                    return {false, "Mismatched brackets: '" + string(1, opening) + "' at position " + 
                           to_string(opening_pos) + " and '" + string(1, c) + "' at position " + to_string(i)};
                }
            }
            else {
                cout << "Ignore (not a bracket)" << endl;
            }
        }
        
        if (!brackets.empty()) {
            int unclosed_pos = brackets.top().second;
            char unclosed_char = brackets.top().first;
            return {false, "Unmatched opening bracket '" + string(1, unclosed_char) + 
                   "' at position " + to_string(unclosed_pos)};
        }
        
        cout << "\nResult: BALANCED ✓" << endl;
        return {true, "Expression is properly balanced"};
    }
    
    // Problem 2: Infix to Postfix Conversion
    string infixToPostfix(const string& infix) {
        cout << "\n=== INFIX TO POSTFIX CONVERSION ===" << endl;
        cout << "Infix: " << infix << endl;
        
        stack<char> operators;
        string postfix = "";
        
        cout << "\nConversion process:" << endl;
        cout << "Char | Action           | Operator Stack | Postfix" << endl;
        cout << "-----|------------------|----------------|--------" << endl;
        
        for (char c : infix) {
            cout << setw(4) << c << " | ";
            
            if (isspace(c)) {
                cout << setw(16) << "Skip space" << " | ";
            }
            else if (isalnum(c)) {
                postfix += c;
                cout << setw(16) << "Add to postfix" << " | ";
            }
            else if (c == '(') {
                operators.push(c);
                cout << setw(16) << "Push (" << " | ";
            }
            else if (c == ')') {
                while (!operators.empty() && operators.top() != '(') {
                    postfix += operators.top();
                    operators.pop();
                }
                if (!operators.empty()) operators.pop(); // Remove '('
                cout << setw(16) << "Pop until (" << " | ";
            }
            else if (isOperator(c)) {
                while (!operators.empty() && operators.top() != '(' &&
                       (getPrecedence(operators.top()) > getPrecedence(c) ||
                        (getPrecedence(operators.top()) == getPrecedence(c) && !isRightAssociative(c)))) {
                    postfix += operators.top();
                    operators.pop();
                }
                operators.push(c);
                cout << setw(16) << "Handle operator" << " | ";
            }
            
            // Print operator stack
            stack<char> temp = operators;
            string stack_str = "";
            while (!temp.empty()) {
                stack_str = temp.top() + stack_str;
                temp.pop();
            }
            cout << setw(14) << (stack_str.empty() ? "empty" : stack_str) << " | " << postfix << endl;
        }
        
        // Pop remaining operators
        while (!operators.empty()) {
            postfix += operators.top();
            operators.pop();
        }
        
        cout << "\nFinal Postfix: " << postfix << endl;
        return postfix;
    }
    
    // Problem 3: Postfix Expression Evaluation
    double evaluatePostfix(const string& postfix) {
        cout << "\n=== POSTFIX EXPRESSION EVALUATION ===" << endl;
        cout << "Postfix: " << postfix << endl;
        
        stack<double> operands;
        
        cout << "\nEvaluation process:" << endl;
        cout << "Char | Action    | Operand Stack" << endl;
        cout << "-----|-----------|---------------" << endl;
        
        for (char c : postfix) {
            cout << setw(4) << c << " | ";
            
            if (isspace(c)) {
                cout << setw(9) << "Skip" << " | ";
            }
            else if (isdigit(c)) {
                double value = c - '0';
                operands.push(value);
                cout << setw(9) << "Push " + to_string((int)value) << " | ";
            }
            else if (isOperator(c)) {
                if (operands.size() < 2) {
                    throw runtime_error("Insufficient operands for operator " + string(1, c));
                }
                
                double b = operands.top(); operands.pop();
                double a = operands.top(); operands.pop();
                
                double result = applyOperation(a, b, c);
                operands.push(result);
                
                cout << setw(9) << ("Apply " + string(1, c)) << " | ";
            }
            
            // Print operand stack
            stack<double> temp = operands;
            vector<double> stack_values;
            while (!temp.empty()) {
                stack_values.push_back(temp.top());
                temp.pop();
            }
            reverse(stack_values.begin(), stack_values.end());
            
            string stack_str = "";
            for (double val : stack_values) {
                if (!stack_str.empty()) stack_str += " ";
                stack_str += to_string((int)val);
            }
            
            cout << (stack_str.empty() ? "empty" : stack_str) << endl;
        }
        
        if (operands.size() != 1) {
            throw runtime_error("Invalid expression: " + to_string(operands.size()) + " values remaining");
        }
        
        double result = operands.top();
        cout << "\nFinal Result: " << result << endl;
        return result;
    }
    
    // Problem 4: Infix Expression Evaluation (Direct)
    double evaluateInfix(const string& infix) {
        cout << "\n=== DIRECT INFIX EVALUATION ===" << endl;
        cout << "Infix: " << infix << endl;
        
        stack<double> values;
        stack<char> operators;
        
        cout << "\nEvaluation process:" << endl;
        cout << "Char | Action           | Values Stack | Operators Stack" << endl;
        cout << "-----|------------------|--------------|----------------" << endl;
        
        for (int i = 0; i < infix.length(); i++) {
            char c = infix[i];
            cout << setw(4) << c << " | ";
            
            if (isspace(c)) {
                cout << setw(16) << "Skip space" << " | ";
            }
            else if (isdigit(c)) {
                // Parse multi-digit numbers
                double value = 0;
                while (i < infix.length() && isdigit(infix[i])) {
                    value = value * 10 + (infix[i] - '0');
                    i++;
                }
                i--; // Adjust for the extra increment
                
                values.push(value);
                cout << setw(16) << ("Push " + to_string((int)value)) << " | ";
            }
            else if (c == '(') {
                operators.push(c);
                cout << setw(16) << "Push (" << " | ";
            }
            else if (c == ')') {
                while (!operators.empty() && operators.top() != '(') {
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = operators.top(); operators.pop();
                    
                    values.push(applyOperation(a, b, op));
                }
                operators.pop(); // Remove '('
                cout << setw(16) << "Evaluate until (" << " | ";
            }
            else if (isOperator(c)) {
                while (!operators.empty() && operators.top() != '(' &&
                       (getPrecedence(operators.top()) > getPrecedence(c) ||
                        (getPrecedence(operators.top()) == getPrecedence(c) && !isRightAssociative(c)))) {
                    
                    double b = values.top(); values.pop();
                    double a = values.top(); values.pop();
                    char op = operators.top(); operators.pop();
                    
                    values.push(applyOperation(a, b, op));
                }
                operators.push(c);
                cout << setw(16) << ("Push " + string(1, c)) << " | ";
            }
            
            // Print stacks
            stack<double> temp_val = values;
            string val_str = "";
            while (!temp_val.empty()) {
                if (!val_str.empty()) val_str = " " + val_str;
                val_str = to_string((int)temp_val.top()) + val_str;
                temp_val.pop();
            }
            
            stack<char> temp_op = operators;
            string op_str = "";
            while (!temp_op.empty()) {
                op_str = temp_op.top() + op_str;
                temp_op.pop();
            }
            
            cout << setw(12) << (val_str.empty() ? "empty" : val_str) << " | " 
                 << setw(14) << (op_str.empty() ? "empty" : op_str) << endl;
        }
        
        // Process remaining operators
        while (!operators.empty()) {
            double b = values.top(); values.pop();
            double a = values.top(); values.pop();
            char op = operators.top(); operators.pop();
            
            values.push(applyOperation(a, b, op));
        }
        
        double result = values.top();
        cout << "\nFinal Result: " << result << endl;
        return result;
    }
    
    // Problem 5: Sliding Window Maximum using Deque
    vector<int> slidingWindowMaximum(const vector<int>& arr, int k) {
        cout << "\n=== SLIDING WINDOW MAXIMUM ===" << endl;
        cout << "Array: ";
        for (int x : arr) cout << x << " ";
        cout << endl;
        cout << "Window size: " << k << endl;
        
        deque<int> dq; // Stores indices
        vector<int> result;
        
        cout << "\nSliding window process:" << endl;
        cout << "i | Element | Window        | Deque (indices) | Maximum" << endl;
        cout << "--|---------|---------------|-----------------|--------" << endl;
        
        for (int i = 0; i < arr.size(); i++) {
            // Remove elements outside current window
            while (!dq.empty() && dq.front() <= i - k) {
                dq.pop_front();
            }
            
            // Remove elements smaller than current element
            while (!dq.empty() && arr[dq.back()] <= arr[i]) {
                dq.pop_back();
            }
            
            dq.push_back(i);
            
            cout << setw(1) << i << " | " << setw(7) << arr[i] << " | ";
            
            // Print current window
            string window = "";
            for (int j = max(0, i - k + 1); j <= i && i >= k - 1; j++) {
                if (!window.empty()) window += " ";
                window += to_string(arr[j]);
            }
            cout << setw(13) << (window.empty() ? "forming..." : window) << " | ";
            
            // Print deque indices
            string deque_str = "";
            for (int idx = 0; idx < dq.size(); idx++) {
                if (!deque_str.empty()) deque_str += " ";
                deque_str += to_string(dq[idx]);
            }
            cout << setw(15) << deque_str << " | ";
            
            // Add maximum to result if window is complete
            if (i >= k - 1) {
                int maximum = arr[dq.front()];
                result.push_back(maximum);
                cout << setw(6) << maximum << endl;
            } else {
                cout << setw(6) << "-" << endl;
            }
        }
        
        cout << "\nSliding window maximums: ";
        for (int max_val : result) {
            cout << max_val << " ";
        }
        cout << endl;
        
        return result;
    }
    
    // Problem 6: Next Greater Element using Stack
    vector<int> nextGreaterElements(const vector<int>& arr) {
        cout << "\n=== NEXT GREATER ELEMENTS ===" << endl;
        cout << "Array: ";
        for (int x : arr) cout << x << " ";
        cout << endl;
        
        int n = arr.size();
        vector<int> result(n, -1);
        stack<int> st; // Stores indices
        
        cout << "\nFinding next greater elements:" << endl;
        cout << "i | Element | Stack (indices) | Action           | Result so far" << endl;
        cout << "--|---------|-----------------|------------------|---------------" << endl;
        
        for (int i = 0; i < n; i++) {
            cout << setw(1) << i << " | " << setw(7) << arr[i] << " | ";
            
            // Pop elements that are smaller than current element
            while (!st.empty() && arr[st.top()] < arr[i]) {
                int idx = st.top();
                st.pop();
                result[idx] = arr[i];
            }
            
            st.push(i);
            
            // Print stack state
            stack<int> temp = st;
            string stack_str = "";
            vector<int> indices;
            while (!temp.empty()) {
                indices.push_back(temp.top());
                temp.pop();
            }
            reverse(indices.begin(), indices.end());
            for (int idx : indices) {
                if (!stack_str.empty()) stack_str += " ";
                stack_str += to_string(idx);
            }
            
            cout << setw(15) << (stack_str.empty() ? "empty" : stack_str) << " | ";
            
            // Print action
            string action = "Push " + to_string(i);
            if (!stack_str.empty() && indices.size() < i + 1) {
                action = "Pop & set, Push " + to_string(i);
            }
            cout << setw(16) << action << " | ";
            
            // Print current result
            string result_str = "";
            for (int j = 0; j <= i; j++) {
                if (!result_str.empty()) result_str += " ";
                result_str += (result[j] == -1 ? "-1" : to_string(result[j]));
            }
            cout << result_str << endl;
        }
        
        cout << "\nNext greater elements: ";
        for (int nge : result) {
            cout << nge << " ";
        }
        cout << endl;
        
        return result;
    }
    
    // Problem 7: Expression Tree Construction and Evaluation
    struct TreeNode {
        char data;
        TreeNode* left;
        TreeNode* right;
        
        TreeNode(char c) : data(c), left(nullptr), right(nullptr) {}
    };
    
    TreeNode* buildExpressionTree(const string& postfix) {
        cout << "\n=== EXPRESSION TREE CONSTRUCTION ===" << endl;
        cout << "Postfix: " << postfix << endl;
        
        stack<TreeNode*> st;
        
        cout << "\nTree construction process:" << endl;
        cout << "Char | Action           | Stack size" << endl;
        cout << "-----|------------------|------------" << endl;
        
        for (char c : postfix) {
            if (isspace(c)) continue;
            
            cout << setw(4) << c << " | ";
            
            TreeNode* node = new TreeNode(c);
            
            if (isOperator(c)) {
                if (st.size() < 2) {
                    throw runtime_error("Invalid expression for tree construction");
                }
                
                node->right = st.top(); st.pop();
                node->left = st.top(); st.pop();
                
                cout << setw(16) << "Create op node" << " | ";
            } else {
                cout << setw(16) << "Create leaf node" << " | ";
            }
            
            st.push(node);
            cout << setw(10) << st.size() << endl;
        }
        
        if (st.size() != 1) {
            throw runtime_error("Invalid expression tree");
        }
        
        return st.top();
    }
    
    void printInorder(TreeNode* root, string& result) {
        if (!root) return;
        
        if (root->left || root->right) result += "(";
        printInorder(root->left, result);
        result += root->data;
        printInorder(root->right, result);
        if (root->left || root->right) result += ")";
    }
    
    void printPreorder(TreeNode* root, string& result) {
        if (!root) return;
        result += root->data;
        printPreorder(root->left, result);
        printPreorder(root->right, result);
    }
    
    double evaluateExpressionTree(TreeNode* root) {
        if (!root) return 0;
        
        if (!root->left && !root->right) {
            return root->data - '0'; // Leaf node (operand)
        }
        
        double left_val = evaluateExpressionTree(root->left);
        double right_val = evaluateExpressionTree(root->right);
        
        return applyOperation(left_val, right_val, root->data);
    }
};

int main() {
    ios_base::sync_with_stdio(false);
    cin.tie(NULL);
    
    ExpressionEvaluator evaluator;
    
    int choice;
    while (true) {
        cout << "\n=== EXPRESSION EVALUATOR ===" << endl;
        cout << "1. Check Balanced Parentheses" << endl;
        cout << "2. Convert Infix to Postfix" << endl;
        cout << "3. Evaluate Postfix Expression" << endl;
        cout << "4. Evaluate Infix Expression (Direct)" << endl;
        cout << "5. Sliding Window Maximum" << endl;
        cout << "6. Next Greater Elements" << endl;
        cout << "7. Expression Tree Operations" << endl;
        cout << "8. Complete Expression Analysis" << endl;
        cout << "9. Keluar" << endl;
        cout << "Pilihan: ";
        cin >> choice;
        
        switch (choice) {
            case 1: {
                string expression;
                cout << "Masukkan expression: ";
                cin.ignore();
                getline(cin, expression);
                
                auto [isBalanced, message] = evaluator.checkBalancedParentheses(expression);
                
                cout << "\nResult: " << (isBalanced ? "BALANCED" : "NOT BALANCED") << endl;
                cout << "Message: " << message << endl;
                break;
            }
            
            case 2: {
                string infix;
                cout << "Masukkan infix expression: ";
                cin.ignore();
                getline(cin, infix);
                
                try {
                    string postfix = evaluator.infixToPostfix(infix);
                    cout << "\nConversion successful!" << endl;
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            
            case 3: {
                string postfix;
                cout << "Masukkan postfix expression: ";
                cin.ignore();
                getline(cin, postfix);
                
                try {
                    double result = evaluator.evaluatePostfix(postfix);
                    cout << "\nEvaluation successful!" << endl;
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            
            case 4: {
                string infix;
                cout << "Masukkan infix expression: ";
                cin.ignore();
                getline(cin, infix);
                
                try {
                    double result = evaluator.evaluateInfix(infix);
                    cout << "\nEvaluation successful!" << endl;
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            
            case 5: {
                int n, k;
                cout << "Masukkan ukuran array: ";
                cin >> n;
                cout << "Masukkan ukuran window: ";
                cin >> k;
                
                vector<int> arr(n);
                cout << "Masukkan elemen array: ";
                for (int i = 0; i < n; i++) {
                    cin >> arr[i];
                }
                
                if (k > n || k <= 0) {
                    cout << "Ukuran window tidak valid!" << endl;
                    break;
                }
                
                vector<int> result = evaluator.slidingWindowMaximum(arr, k);
                
                cout << "\nTime complexity: O(n)" << endl;
                cout << "Space complexity: O(k)" << endl;
                break;
            }
            
            case 6: {
                int n;
                cout << "Masukkan ukuran array: ";
                cin >> n;
                
                vector<int> arr(n);
                cout << "Masukkan elemen array: ";
                for (int i = 0; i < n; i++) {
                    cin >> arr[i];
                }
                
                vector<int> nge = evaluator.nextGreaterElements(arr);
                
                cout << "\nArray analysis:" << endl;
                cout << "Index | Element | Next Greater" << endl;
                cout << "------|---------|-------------" << endl;
                for (int i = 0; i < n; i++) {
                    cout << setw(5) << i << " | " << setw(7) << arr[i] 
                         << " | " << setw(11) << (nge[i] == -1 ? "None" : to_string(nge[i])) << endl;
                }
                break;
            }
            
            case 7: {
                string postfix;
                cout << "Masukkan postfix expression untuk tree: ";
                cin.ignore();
                getline(cin, postfix);
                
                try {
                    ExpressionEvaluator::TreeNode* root = evaluator.buildExpressionTree(postfix);
                    
                    cout << "\nExpression tree created!" << endl;
                    
                    string inorder = "", preorder = "";
                    evaluator.printInorder(root, inorder);
                    evaluator.printPreorder(root, preorder);
                    
                    cout << "Inorder (with parentheses): " << inorder << endl;
                    cout << "Preorder: " << preorder << endl;
                    
                    double tree_result = evaluator.evaluateExpressionTree(root);
                    cout << "Tree evaluation result: " << tree_result << endl;
                    
                } catch (const exception& e) {
                    cout << "Error: " << e.what() << endl;
                }
                break;
            }
            
            case 8: {
                string expression;
                cout << "Masukkan infix expression untuk analisis lengkap: ";
                cin.ignore();
                getline(cin, expression);
                
                cout << "\n=== COMPLETE EXPRESSION ANALYSIS ===" << endl;
                
                // 1. Check balanced parentheses
                auto [isBalanced, balance_msg] = evaluator.checkBalancedParentheses(expression);
                cout << "1. Balanced check: " << (isBalanced ? "PASS ✓" : "FAIL ✗") << endl;
                
                if (!isBalanced) {
                    cout << "   Error: " << balance_msg << endl;
                    break;
                }
                
                try {
                    // 2. Convert to postfix
                    string postfix = evaluator.infixToPostfix(expression);
                    
                    // 3. Evaluate both ways
                    double infix_result = evaluator.evaluateInfix(expression);
                    double postfix_result = evaluator.evaluatePostfix(postfix);
                    
                    cout << "2. Infix evaluation: " << infix_result << endl;
                    cout << "3. Postfix evaluation: " << postfix_result << endl;
                    cout << "4. Results match: " << (abs(infix_result - postfix_result) < 1e-9 ? "YES ✓" : "NO ✗") << endl;
                    
                    // 5. Build and evaluate expression tree
                    ExpressionEvaluator::TreeNode* root = evaluator.buildExpressionTree(postfix);
                    double tree_result = evaluator.evaluateExpressionTree(root);
                    
                    cout << "5. Tree evaluation: " << tree_result << endl;
                    cout << "6. All methods consistent: " << 
                           (abs(infix_result - tree_result) < 1e-9 ? "YES ✓" : "NO ✗") << endl;
                    
                } catch (const exception& e) {
                    cout << "Error during analysis: " << e.what() << endl;
                }
                break;
            }
            
            case 9:
                cout << "Terima kasih!" << endl;
                return 0;
                
            default:
                cout << "Pilihan tidak valid!" << endl;
        }
    }
    
    return 0;
}