#!/bin/bash

echo "🚀 DEMO MATERI BAB 3: STRUKTUR PERULANGAN"
echo "=========================================="
echo ""

# Compile all programs
echo "📦 Mengompilasi semua program..."
g++ -std=c++17 -O2 soal1_factorial.cpp -o soal1
g++ -std=c++17 -O2 soal2_fibonacci.cpp -o soal2  
g++ -std=c++17 -O2 soal3_prime_counter.cpp -o soal3
g++ -std=c++17 -O2 soal4_pattern_generator.cpp -o soal4
g++ -std=c++17 -O2 soal5_digital_root.cpp -o soal5
g++ -std=c++17 -O2 soal6_perfect_number.cpp -o soal6

echo "✅ Kompilasi selesai!"
echo ""

# Test Soal 1: Factorial
echo "🎯 TEST SOAL 1: Factorial Calculator"
echo "Input: 5"
echo "5" | ./soal1
echo ""

# Test Soal 2: Fibonacci
echo "🎯 TEST SOAL 2: Fibonacci Sequence"
echo "Input: 8"
echo "8" | ./soal2
echo ""

# Test Soal 3: Prime Counter
echo "🎯 TEST SOAL 3: Prime Counter"
echo "Input: range 10-30"
echo -e "10\n30" | ./soal3
echo ""

# Test Soal 4: Pattern Generator
echo "🎯 TEST SOAL 4: Pattern Generator"
echo "Input: Pola 1 (segitiga angka), ukuran 5"
echo -e "1\n5" | ./soal4
echo ""

echo "🎯 TEST SOAL 4B: Pattern Generator - Diamond"
echo "Input: Pola 2 (diamond), ukuran 4"
echo -e "2\n4" | ./soal4
echo ""

# Test Soal 5: Digital Root
echo "🎯 TEST SOAL 5: Digital Root Calculator"
echo "Input: 9875"
echo "9875" | ./soal5
echo ""

# Test Soal 6: Perfect Number
echo "🎯 TEST SOAL 6: Perfect Number Finder"
echo "Input: Mode 2 (analisis), bilangan 28"
echo -e "2\n28" | ./soal6
echo ""

echo "🏆 DEMO SELESAI! Semua program loop berhasil dijalankan."
echo ""
echo "📋 KONSEP YANG TELAH DIPELAJARI:"
echo "   ✅ For loop dan variasi"
echo "   ✅ While loop dan kondisi"  
echo "   ✅ Do-while untuk menu system"
echo "   ✅ Nested loop untuk pattern"
echo "   ✅ Break dan continue"
echo "   ✅ Loop optimization"
echo "   ✅ Mathematical algorithms"
echo "   ✅ Pattern generation"
echo ""
echo "🎯 SIAP UNTUK ALGORITMA YANG LEBIH KOMPLEKS!"