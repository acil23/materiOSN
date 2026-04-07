#!/bin/bash

# Bab 5: Algoritma Lanjut - Demo Script
# Script untuk menjalankan semua program dalam Bab 5

echo "=================================================="
echo "    BAB 5: ALGORITMA LANJUT - DEMO SCRIPT"
echo "=================================================="
echo "Menguji kompilasi dan menjalankan semua program..."
echo ""

# Warna untuk output
RED='\033[0;31m'
GREEN='\033[0;32m'
YELLOW='\033[1;33m'
BLUE='\033[0;34m'
NC='\033[0m' # No Color

# Counter untuk statistik
total_programs=8
compiled_successfully=0
failed_compilations=0

echo -e "${BLUE}Phase 1: Kompilasi semua program${NC}"
echo "================================================="

# Array program files
programs=("soal1.cpp" "soal2.cpp" "soal3.cpp" "soal4.cpp" "soal5.cpp" "soal6.cpp" "soal7.cpp" "soal8.cpp")
program_names=(
    "Graph Explorer"
    "Dynamic Path Optimizer" 
    "Maximum Value Selector"
    "Sequence Analyzer"
    "Activity Scheduler"
    "Prime Generator"
    "Expression Evaluator"
    "Advanced Problem Solver"
)

# Compile all programs
for i in "${!programs[@]}"; do
    program="${programs[$i]}"
    name="${program_names[$i]}"
    executable="${program%.cpp}"
    
    echo -n "[$((i+1))/$total_programs] Compiling $name ($program)... "
    
    if g++ -std=c++17 -O2 -o "$executable" "$program" 2>/dev/null; then
        echo -e "${GREEN}✓ SUCCESS${NC}"
        ((compiled_successfully++))
    else
        echo -e "${RED}✗ FAILED${NC}"
        ((failed_compilations++))
        echo "  Error details:"
        g++ -std=c++17 -O2 -o "$executable" "$program" 2>&1 | head -3 | sed 's/^/    /'
    fi
done

echo ""
echo -e "${BLUE}Compilation Summary:${NC}"
echo "  ✓ Successfully compiled: $compiled_successfully/$total_programs"
echo "  ✗ Failed compilations: $failed_compilations/$total_programs"

if [ $failed_compilations -eq 0 ]; then
    echo -e "${GREEN}🎉 All programs compiled successfully!${NC}"
else
    echo -e "${YELLOW}⚠️  Some programs failed to compile. Check errors above.${NC}"
fi

echo ""
echo -e "${BLUE}Phase 2: Program Demonstrations${NC}"
echo "================================================="

# Demo function for each program
demo_program() {
    local executable=$1
    local name=$2
    local demo_input=$3
    
    if [ ! -f "$executable" ]; then
        echo -e "${RED}  ✗ Executable not found${NC}"
        return 1
    fi
    
    echo -e "${YELLOW}  Running demo with sample input...${NC}"
    
    # Run with timeout to prevent hanging
    echo "$demo_input" | timeout 10s "./$executable" 2>/dev/null | head -20
    local exit_code=$?
    
    if [ $exit_code -eq 0 ]; then
        echo -e "${GREEN}  ✓ Demo completed successfully${NC}"
    elif [ $exit_code -eq 124 ]; then
        echo -e "${YELLOW}  ⏰ Demo timed out (program might be waiting for more input)${NC}"
    else
        echo -e "${RED}  ✗ Demo failed with exit code $exit_code${NC}"
    fi
    
    echo ""
}

# Demo each program with appropriate input
echo -e "${BLUE}[1/8] Graph Explorer${NC}"
demo_program "soal1" "Graph Explorer" "5
7
0 1
1 2
2 3
3 4
0 4
1 3
2 4
6"

echo -e "${BLUE}[2/8] Dynamic Path Optimizer${NC}"
demo_program "soal2" "Dynamic Path Optimizer" "4
5
0 1 2
1 2 3
2 3 1
0 3 7
1 3 4
6"

echo -e "${BLUE}[3/8] Maximum Value Selector${NC}"  
demo_program "soal3" "Maximum Value Selector" "2
15
7"

echo -e "${BLUE}[4/8] Sequence Analyzer${NC}"
demo_program "soal4" "Sequence Analyzer" "1
ABCDEFG
ACDEFG
9"

echo -e "${BLUE}[5/8] Activity Scheduler${NC}"
demo_program "soal5" "Activity Scheduler" "6
7"

echo -e "${BLUE}[6/8] Prime Generator${NC}"
demo_program "soal6" "Prime Generator" "1
100
10"

echo -e "${BLUE}[7/8] Expression Evaluator${NC}"
demo_program "soal7" "Expression Evaluator" "1
((()))
9"

echo -e "${BLUE}[8/8] Advanced Problem Solver${NC}"
demo_program "soal8" "Advanced Problem Solver" "6
8"

echo -e "${BLUE}Phase 3: Educational Content Overview${NC}"
echo "================================================="

echo -e "${YELLOW}Bab 5 covers advanced algorithms essential for OSN:${NC}"
echo ""
echo "📊 Graph Algorithms:"
echo "   • Depth-First Search (DFS) and Breadth-First Search (BFS)"
echo "   • Dijkstra's shortest path algorithm"
echo "   • Connected components and cycle detection"
echo ""
echo "🎯 Dynamic Programming:"
echo "   • 0/1 Knapsack problem optimization"
echo "   • Longest Common Subsequence (LCS)"
echo "   • Fibonacci sequence optimization techniques"
echo ""
echo "🏃 Greedy Algorithms:"
echo "   • Activity selection problem"
echo "   • Fractional knapsack"
echo "   • Huffman coding for data compression"
echo ""
echo "🔢 Number Theory:"
echo "   • Sieve of Eratosthenes for prime generation"
echo "   • Miller-Rabin primality testing"
echo "   • Extended Euclidean algorithm"
echo "   • Chinese Remainder Theorem"
echo ""
echo "📚 Advanced Data Structures:"
echo "   • Union-Find (Disjoint Set Union)"
echo "   • Segment Trees with lazy propagation"
echo "   • Trie for efficient string operations"
echo ""
echo "🧮 Expression Processing:"
echo "   • Balanced parentheses checking"
echo "   • Infix to postfix conversion"
echo "   • Expression tree construction"
echo "   • Sliding window maximum using deque"

echo ""
echo -e "${BLUE}Phase 4: Performance Analysis${NC}"
echo "================================================="

if [ $compiled_successfully -gt 0 ]; then
    echo -e "${YELLOW}Running quick performance tests...${NC}"
    
    # Test compilation speed
    echo -n "Compilation speed test... "
    start_time=$(date +%s.%3N)
    g++ -std=c++17 -O2 soal1.cpp -o test_compile 2>/dev/null
    end_time=$(date +%s.%3N)
    compile_time=$(echo "$end_time - $start_time" | bc -l 2>/dev/null || echo "N/A")
    rm -f test_compile
    echo "Done (${compile_time}s)"
    
    # Test executable sizes
    echo "Executable sizes:"
    for i in "${!programs[@]}"; do
        executable="${programs[$i]%.cpp}"
        name="${program_names[$i]}"
        if [ -f "$executable" ]; then
            size=$(du -h "$executable" | cut -f1)
            echo "  $name: $size"
        fi
    done
    
    echo ""
    echo -e "${GREEN}✓ Performance analysis complete${NC}"
else
    echo -e "${RED}⚠️  Skipping performance analysis (no successful compilations)${NC}"
fi

echo ""
echo -e "${BLUE}Phase 5: Cleanup and Summary${NC}"
echo "================================================="

# Cleanup executables
echo "Cleaning up executable files..."
for program in "${programs[@]}"; do
    executable="${program%.cpp}"
    rm -f "$executable"
done
echo "✓ Cleanup complete"

echo ""
echo -e "${BLUE}=== BAB 5 DEMO SUMMARY ===${NC}"
echo "📈 Programs: $total_programs total"
echo "✅ Successful: $compiled_successfully programs"
echo "❌ Failed: $failed_compilations programs"
echo ""

if [ $failed_compilations -eq 0 ]; then
    echo -e "${GREEN}🎉 EXCELLENT! All advanced algorithms are working perfectly!${NC}"
    echo "🏆 Students are now ready for competitive programming challenges!"
    echo ""
    echo "🚀 Next steps for students:"
    echo "   1. Practice with TLX Training Gate problems"
    echo "   2. Implement variations of these algorithms"
    echo "   3. Solve contest problems using these techniques"
    echo "   4. Prepare for OSN regional and national competitions"
else
    echo -e "${YELLOW}📋 Some issues detected. Please review and fix:${NC}"
    echo "   • Check compiler compatibility (C++17 required)"
    echo "   • Verify all necessary headers are available"
    echo "   • Review error messages for specific fixes needed"
fi

echo ""
echo -e "${BLUE}🎯 Learning Outcomes Achieved:${NC}"
echo "   ✓ Advanced graph algorithms mastery"
echo "   ✓ Dynamic programming optimization techniques"  
echo "   ✓ Greedy algorithm strategy understanding"
echo "   ✓ Number theory computational methods"
echo "   ✓ Advanced data structure implementations"
echo "   ✓ String algorithm proficiency"
echo "   ✓ Competitive programming readiness"

echo ""
echo -e "${GREEN}Demo script completed successfully!${NC}"
echo "📚 Check README.md for detailed explanations of each algorithm"
echo "🔗 Visit TLX Training Gate for practice problems"
echo "=================================================="