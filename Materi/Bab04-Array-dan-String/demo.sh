#!/bin/bash

echo "================================================"
echo "🚀 BAB 4: ARRAY DAN STRING - DEMO SCRIPT"
echo "================================================"
echo

# Compile all programs
echo "📝 Compiling all C++ programs..."
echo

programs=("soal1" "soal2" "soal3" "soal4" "soal5" "soal6" "soal7" "soal8")
compiled_programs=()

for program in "${programs[@]}"; do
    echo "Compiling $program.cpp..."
    if g++ -o "$program" "$program.cpp" -std=c++17; then
        compiled_programs+=("$program")
        echo "✅ $program compiled successfully"
    else
        echo "❌ $program failed to compile"
    fi
done

echo
echo "📊 Compilation Summary: ${#compiled_programs[@]}/${#programs[@]} programs compiled successfully"
echo

# Demo each program with sample input
echo "🎬 Running demonstration for all programs..."
echo "=============================================="
echo

# SOAL 1: Array Statistics Calculator
if [[ " ${compiled_programs[@]} " =~ " soal1 " ]]; then
    echo "1️⃣  ARRAY STATISTICS CALCULATOR"
    echo "================================"
    echo "Input: 5 numbers: 85 92 78 96 89"
    echo
    echo "5
85 92 78 96 89" | ./soal1
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 2: String Pattern Matcher (automated demo)
if [[ " ${compiled_programs[@]} " =~ " soal2 " ]]; then
    echo "2️⃣  STRING PATTERN MATCHER"
    echo "==========================="
    echo "Demo: Searching for 'program' in 'Programming is fun programming'"
    echo
    # Create input file for automated demo
    cat << EOF > temp_input2.txt
Programming is fun programming
1
program
6
EOF
    ./soal2 < temp_input2.txt
    rm -f temp_input2.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 3: Matrix Diagonal Processor
if [[ " ${compiled_programs[@]} " =~ " soal3 " ]]; then
    echo "3️⃣  MATRIX DIAGONAL PROCESSOR"
    echo "============================="
    echo "Input: 3x3 matrix"
    echo "1 2 3"
    echo "4 5 6"  
    echo "7 8 9"
    echo
    # Create input for matrix demo
    cat << EOF > temp_input3.txt
3 3
1 2 3
4 5 6
7 8 9
1
6
EOF
    ./soal3 < temp_input3.txt
    rm -f temp_input3.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 4: Efficient Array Sorter
if [[ " ${compiled_programs[@]} " =~ " soal4 " ]]; then
    echo "4️⃣  EFFICIENT ARRAY SORTER"
    echo "=========================="
    echo "Demo: Sorting array [64, 34, 25, 12, 22, 11, 90] with Bubble Sort"
    echo
    cat << EOF > temp_input4.txt
1
7
64 34 25 12 22 11 90
1
n
8
EOF
    ./soal4 < temp_input4.txt
    rm -f temp_input4.txt
    echo
    echo "Press Enter to continue..."
    read -r  
    echo
fi

# SOAL 5: Character Frequency Analyzer
if [[ " ${compiled_programs[@]} " =~ " soal5 " ]]; then
    echo "5️⃣  CHARACTER FREQUENCY ANALYZER"
    echo "==============================="
    echo "Demo: Analyzing text 'Hello World Programming'"
    echo
    cat << EOF > temp_input5.txt
Hello World Programming

1
7
EOF
    ./soal5 < temp_input5.txt
    rm -f temp_input5.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 6: 2D Array Path Finder  
if [[ " ${compiled_programs[@]} " =~ " soal6 " ]]; then
    echo "6️⃣  2D ARRAY PATH FINDER"
    echo "========================"
    echo "Demo: Finding path in 3x3 grid from (0,0) to (2,2)"
    echo
    cat << EOF > temp_input6.txt
3 3
1 1 1
1 0 1
1 1 1
1
0 0
2 2
6
EOF
    ./soal6 < temp_input6.txt
    rm -f temp_input6.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 7: String Palindrome Generator
if [[ " ${compiled_programs[@]} " =~ " soal7 " ]]; then
    echo "7️⃣  STRING PALINDROME GENERATOR" 
    echo "==============================="
    echo "Demo: Checking 'racecar' and generating palindrome from 'hello'"
    echo
    cat << EOF > temp_input7.txt
1
racecar
2
hello
6
EOF
    ./soal7 < temp_input7.txt
    rm -f temp_input7.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

# SOAL 8: Advanced Array Merger
if [[ " ${compiled_programs[@]} " =~ " soal8 " ]]; then
    echo "8️⃣  ADVANCED ARRAY MERGER"
    echo "========================="
    echo "Demo: Merging two arrays [1,3,5] and [2,4,6]"
    echo
    cat << EOF > temp_input8.txt
2
3
1 3 5
3  
2 4 6
1
1
2
11
EOF
    ./soal8 < temp_input8.txt
    rm -f temp_input8.txt
    echo
    echo "Press Enter to continue..."
    read -r
    echo
fi

echo "🎯 DEMO SUMMARY"
echo "==============="
echo "✅ Array Statistics: Calculated mean, median, mode, min/max"
echo "✅ Pattern Matching: Found patterns in text with frequency analysis" 
echo "✅ Matrix Operations: Processed diagonal sums and statistics"
echo "✅ Array Sorting: Demonstrated multiple sorting algorithms with performance"
echo "✅ Character Analysis: Analyzed character frequency and patterns"
echo "✅ Path Finding: Found shortest paths in 2D grids"
echo "✅ Palindrome Processing: Generated and analyzed palindromic strings"
echo "✅ Array Merging: Advanced merging techniques with multiple strategies"
echo
echo "🏆 All programs demonstrate core array and string concepts!"
echo "📚 Ready for TLX Chapter 6 (Arrays) and Chapter 7 (Strings)"
echo "🎯 OSN-level data structure manipulation achieved!"
echo
echo "Next: Continue to Bab 5 - Advanced Algorithms"
echo "================================================"