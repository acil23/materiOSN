#!/bin/bash

echo "🚀 DEMO MATERI BAB 1: DASAR-DASAR PEMROGRAMAN"
echo "============================================="
echo ""

# Compile all programs
echo "📦 Mengompilasi semua program..."
g++ -std=c++17 -O2 soal1_grade_siswa.cpp -o soal1
g++ -std=c++17 -O2 soal2_operasi_matematika.cpp -o soal2  
g++ -std=c++17 -O2 soal3_konversi_suhu.cpp -o soal3
g++ -std=c++17 -O2 soal4_kalkulator_persegi.cpp -o soal4
g++ -std=c++17 -O2 soal5_konversi_waktu.cpp -o soal5
g++ -std=c++17 -O2 soal6_cek_prima.cpp -o soal6
g++ -std=c++17 -O2 soal7_pola_bintang.cpp -o soal7

echo "✅ Kompilasi selesai!"
echo ""

# Test Soal 1: Grade Siswa
echo "🎯 TEST SOAL 1: Grade Siswa"
echo "Input: 85 90 88"
echo "85 90 88" | ./soal1
echo ""

# Test Soal 2: Operasi Matematika  
echo "🎯 TEST SOAL 2: Operasi Matematika"
echo "Input: 17 5"
echo "17 5" | ./soal2
echo ""

# Test Soal 3: Konversi Suhu
echo "🎯 TEST SOAL 3: Konversi Suhu"
echo "Input: 25"
echo "25" | ./soal3
echo ""

# Test Soal 4: Kalkulator Persegi
echo "🎯 TEST SOAL 4: Kalkulator Persegi Panjang"
echo "Input: 6 8"
echo "6 8" | ./soal4
echo ""

# Test Soal 5: Konversi Waktu
echo "🎯 TEST SOAL 5: Konversi Waktu"
echo "Input: 7384 detik"
echo "7384" | ./soal5
echo ""

# Test Soal 6: Cek Prima
echo "🎯 TEST SOAL 6: Cek Prima"
echo "Input: 17"
echo "17" | ./soal6
echo "Input: 15"  
echo "15" | ./soal6
echo ""

# Test Soal 7: Pola Bintang
echo "🎯 TEST SOAL 7: Pola Bintang"
echo "Input: 5"
echo "5" | ./soal7
echo ""

echo "🏆 DEMO SELESAI! Semua program berhasil dijalankan."