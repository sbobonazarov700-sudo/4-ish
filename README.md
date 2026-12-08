# Mini Shell (C tili)

**Talaba:** Familiya Ism
**Guruh:** SRM002-2
**Fan:** Operatsion tizimlar — 4-topshiriq
**Mavzu:** fork/exec/wait asosidagi mini shell

## Qisqacha tavsif

Bu dastur — Linux terminaliga o'xshash oddiy buyruqlar interpretatori (shell).
U foydalanuvchi kiritgan buyruqni o'qiydi, `fork()` orqali yangi jarayon yaratadi,
`execvp()` bilan dasturni ishga tushiradi va `wait()` bilan tugashini kutadi.

### Imkoniyatlar

- Oddiy buyruqlar: `ls -l` (`fork`, `execvp`, `wait`)
- Pipe: `ls | wc -l` (`pipe`, `dup2`)
- Ichki buyruqlar: `cd`, `exit`
- Faqat 2 ta kutubxona: `<unistd.h>` va `<sys/wait.h>`; kiritish/chiqarish `read()`/`write()` orqali

## Ishga tushirish

Linux yoki WSL kerak (macOS'da ham ishlaydi).

```bash
make          # kompilyatsiya
./minishell   # ishga tushirish
make clean    # tozalash
```

Makefile'siz:

```bash
gcc -Wall main.c -o minishell
./minishell
```

## Namuna

```
minishell$ echo salom
salom
minishell$ ls | wc -l
4
minishell$ exit
```

## Qanday ishlaydi

1. `main()` qatorni `read()` bilan o'qiydi, `parse()` uni so'zlarga ajratadi.
2. `cd` va `exit` shell'ning o'zida bajariladi (child'dagi `chdir` parent'ga ta'sir qilmaydi).
3. `run()` — `fork()` qiladi, child `execvp()` bilan dasturni ishga tushiradi, parent `wait()` bilan kutadi.
4. Pipe bo'lsa, `run()` `pipe()` ochib, ikki child'ning stdout/stdin'ini `dup2()` bilan ulaydi.
