# CPP Module 09

42 okulunun C++ Module 09 projesi. STL konteynerleri, algoritmalar ve C++98 standartları kullanılarak geliştirilmiş üç egzersiz içerir.

## Gereksinimler

- C++ derleyicisi (`g++` veya `clang++`)
- `make`
- C++98 desteği

## Proje Yapısı

```
cpp_module_09/
├── ex00/   # Bitcoin Exchange
├── ex01/   # Reverse Polish Notation (RPN)
└── ex02/   # PmergeMe (Ford-Johnson sıralama)
```

## Derleme

Her egzersiz kendi dizininde bağımsız olarak derlenir:

```bash
cd ex00 && make
cd ex01 && make
cd ex02 && make
```

Temizlik komutları:

```bash
make clean    # Nesne dosyalarını siler
make fclean   # Nesne dosyaları ve çalıştırılabiliri siler
make re       # Yeniden derler
```

---

## ex00 — Bitcoin Exchange

Belirli bir tarihteki Bitcoin miktarının değerini, `data.csv` veritabanındaki döviz kurlarına göre hesaplar.

### Kullanım

```bash
./btc <input.txt>
```

- `data.csv`: Tarih ve Bitcoin kuru eşleşmelerini içeren veritabanı dosyası (program çalışma dizininde bulunmalıdır).
- `<input.txt>`: `YYYY-MM-DD | value` formatında satırlar içeren giriş dosyası.

### Örnek

Giriş dosyası (`input.txt`):

```
date | value
2011-01-03 | 3
2011-01-03 | 2
2011-01-03 | 1
2011-01-03 | 1.2
2011-01-09 | 1
2012-01-11 | -1
2001-42-42
2012-01-11 | 1
2012-01-11 | 2147483648
```

Çıktı:

```
2011-01-03 => 3 = 0.9
2011-01-03 => 2 = 0.6
...
```

### Özellikler

- Tarih doğrulama (2009–2024 arası)
- Değer aralığı kontrolü (0–1000)
- Veritabanında tam eşleşme yoksa en yakın önceki tarihin kuru kullanılır

---

## ex01 — Reverse Polish Notation (RPN)

Ters Polonya gösterimi (postfix) ile yazılmış aritmetik ifadeleri hesaplar.

### Kullanım

```bash
./RPN "<ifade>"
```

Desteklenen operatörler: `+`, `-`, `*`, `/`

### Örnekler

```bash
./RPN "8 9 * 9 - 9 - 9 - 4 - 1 +"
# Çıktı: 42

./RPN "7 7 * 7 -"
# Çıktı: 42

./RPN "1 2 +"
# Çıktı: 3

./RPN "(1 + 1)"
# Hata: parantez desteklenmez
```

### Kurallar

- Yalnızca tek haneli sayılar (0–9) kabul edilir
- Operatörler iki operand gerektirir
- Sıfıra bölme hata verir

---

## ex02 — PmergeMe

Ford-Johnson (merge-insertion) algoritması ile sıralama yapar ve `std::vector` ile `std::deque` performansını karşılaştırır.

### Kullanım

```bash
./PmergeMe <sayı1> <sayı2> ... <sayıN>
```

### Örnek

```bash
./PmergeMe 3 5 9 7 4
```

Çıktı:

```
Before: 3 5 9 7 4
After: 3 4 5 7 9
Time to process a range of 5 elements with std::vector : ... us
Time to process a range of 5 elements with std::deque  : ... us
```

### Kurallar

- Negatif sayılar kabul edilmez
- Yalnızca pozitif tam sayılar
- `INT_MAX` (2147483647) sınırı geçerli

---

## Derleyici Bayrakları

Tüm egzersizler aşağıdaki bayraklarla derlenir:

```
-Wall -Wextra -Werror -std=c++98
```

## Lisans

Bu proje 42 okulu müfredatının bir parçasıdır.
