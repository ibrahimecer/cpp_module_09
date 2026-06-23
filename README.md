# cpp_module_09

42 School **C++ Module 09** egzersizleri. Üç bağımsız komut satırı programı; her biri kendi dizininde ayrı derlenir.

| Egzersiz | Binary | Konu |
|----------|--------|------|
| `ex00/` | `btc` | Bitcoin kuru hesaplama (CSV + girdi dosyası) |
| `ex01/` | `RPN` | Reverse Polish Notation hesap makinesi |
| `ex02/` | `PmergeMe` | Ford-Johnson sıralama (`vector` vs `deque`) |

## Gereksinimler

- C++98 uyumlu derleyici (`g++` / `c++`)
- `make`

## Repo yapısı

```
.
├── ex00/          # BitcoinExchange → btc
├── ex01/          # RPN → RPN
└── ex02/          # PmergeMe → PmergeMe
```

Her egzersizde: `main.cpp`, sınıf `.hpp`/`.cpp`, `Makefile`.

## Derleme ve çalıştırma

Her egzersiz kendi dizininde derlenir:

```bash
cd ex00 && make
cd ex01 && make
cd ex02 && make
```

Makefile hedefleri: `all`, `clean`, `fclean`, `re`.

### ex00 — `btc`

```bash
cd ex00 && make
./btc input.txt
```

- `data.csv` dosyası çalışma dizininde olmalıdır (Bitcoin kuru veritabanı; repoda yok, ayrıca sağlanmalı).
- Girdi formatı: `YYYY-MM-DD | value`

### ex01 — `RPN`

```bash
cd ex01 && make
./RPN "8 9 * 9 - 9 9 9 + - +"
```

- Tek haneli sayılar (`0`–`9`), operatörler: `+ - * /`

### ex02 — `PmergeMe`

```bash
cd ex02 && make
./PmergeMe 3 5 9 7 4
```

- Pozitif tam sayılar; sıralama süresini `vector` ve `deque` için karşılaştırır.

## Teknik notlar

- Standart: **C++98** (`-Wall -Wextra -Werror`)
- Sınıflar Orthodox Canonical Form kullanır (copy ctor, assignment, dtor)
- Egzersizler arasında paylaşılan kod yok

## Remote

https://github.com/ibrahimecer/cpp_module_09
