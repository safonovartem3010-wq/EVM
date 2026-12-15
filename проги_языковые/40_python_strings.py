# Строка — неизменяемая последовательность символов.
s = 'banana'
t = "abc"
x = s[0]
x = s[1:4]
n = len(s)
ok = 'an' in s

# Поиск и замена
s.find('an')           # 1; при отсутствии -1
s.rfind('an')          # 3
s.index('an')          # 1; при отсутствии ValueError
s.count('an')          # 2
s.replace('an', 'X')
s.startswith('ba')
s.endswith('na')

# Разделение и соединение
'a b c'.split()        # ['a', 'b', 'c']
'a,b,c'.split(',')
'-'.join(['a', 'b'])    # 'a-b'

# Регистр и проверка символов
s.lower()
s.upper()
s.capitalize()
s.title()
s.isalpha()
s.isdigit()
s.isalnum()
s.isspace()
s.islower()
s.isupper()
s.isdecimal()
s.isnumeric()

# Удаление символов с краёв
' abc '.strip()
' abc '.lstrip()
' abc '.rstrip()

x = 2.5
s = f'{x:.2f}'
s = '{} {}'.format('x', x)
