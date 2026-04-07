#!/bin/bash

echo "🚀 DEMO MATERI BAB 2: KONTROL ALUR PROGRAM"
echo "==========================================="
echo ""

# Compile all programs
echo "📦 Mengompilasi semua program..."
g++ -std=c++17 -O2 soal1_kalkulator_bmi.cpp -o soal1
g++ -std=c++17 -O2 soal2_tahun_kabisat.cpp -o soal2  
g++ -std=c++17 -O2 soal3_grade_advanced.cpp -o soal3
g++ -std=c++17 -O2 soal4_validasi_tanggal.cpp -o soal4
g++ -std=c++17 -O2 soal5_klasifikasi_karakter.cpp -o soal5
g++ -std=c++17 -O2 soal6_konverter_angka.cpp -o soal6
g++ -std=c++17 -O2 soal7_sistem_parkir.cpp -o soal7
g++ -std=c++17 -O2 soal8_kalkulator_pajak.cpp -o soal8

echo "✅ Kompilasi selesai!"
echo ""

# Test Soal 1: Kalkulator BMI
echo "🎯 TEST SOAL 1: Kalkulator BMI"
echo "Input: 170 cm, 65 kg"
echo -e "170\n65" | ./soal1
echo ""

# Test Soal 2: Tahun Kabisat
echo "🎯 TEST SOAL 2: Tahun Kabisat"
echo "Input: 2024 (kabisat)"
echo "2024" | ./soal2
echo "Input: 1900 (bukan kabisat)"  
echo "1900" | ./soal2
echo ""

# Test Soal 3: Grade Advanced
echo "🎯 TEST SOAL 3: Grade Calculator Advanced"
echo "Input: Tugas=80, UTS=75, UAS=85"
echo -e "80\n75\n85" | ./soal3
echo ""

# Test Soal 4: Validasi Tanggal
echo "🎯 TEST SOAL 4: Validasi Tanggal"
echo "Input: 29 2 2024 (valid - kabisat)"
echo -e "29\n2\n2024" | ./soal4
echo "Input: 31 4 2024 (invalid - April 30 hari)"
echo -e "31\n4\n2024" | ./soal4
echo ""

# Test Soal 5: Klasifikasi Karakter
echo "🎯 TEST SOAL 5: Klasifikasi Karakter"
echo "Input: A (huruf kapital)"
echo "A" | ./soal5
echo "Input: + (operator)"
echo "+" | ./soal5
echo ""

# Test Soal 6: Konverter Angka
echo "🎯 TEST SOAL 6: Konverter Angka"
echo "Input: 7"
echo "7" | ./soal6
echo ""

# Test Soal 7: Sistem Parkir
echo "🎯 TEST SOAL 7: Sistem Parkir"
echo "Input: C 8 (Mobil 8 jam - maksimal tarif)"
echo -e "C\n8" | ./soal7
echo "Input: M 3 (Motor 3 jam - flat rate)"
echo -e "M\n3" | ./soal7
echo ""

# Test Soal 8: Kalkulator Pajak
echo "🎯 TEST SOAL 8: Kalkulator Pajak"
echo "Input: 75000000 (75 juta - bracket 2)"
echo "75000000" | ./soal8
echo ""

echo "🏆 DEMO SELESAI! Semua program kontrol alur berhasil dijalankan."
echo ""
echo "📋 KONSEP YANG TELAH DIPELAJARI:"
echo "   ✅ If-else dan nested if"
echo "   ✅ Switch-case statements"  
echo "   ✅ Operator perbandingan dan logika"
echo "   ✅ Conditional expressions"
echo "   ✅ Complex decision making"
echo "   ✅ Edge case handling"