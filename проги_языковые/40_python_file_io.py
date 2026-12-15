# Режимы: r — чтение, w — запись, a — дописывание, + — чтение/запись.
# f = open('in.txt', 'r', encoding='utf-8')
# f.read()       — весь остаток файла
# f.read(n)      — до n символов
# f.readline()  — одна строка
# f.readlines() — список строк
# f.write(s)    — запись строки
# f.close()     — закрытие

# Чтение строк и слов
with open('in.txt', encoding='utf-8') as f:
    for line in f:
        for word in line.split():
            print(word)

# Запись
with open('out.txt', 'w', encoding='utf-8') as f:
    f.write('hello\n')
