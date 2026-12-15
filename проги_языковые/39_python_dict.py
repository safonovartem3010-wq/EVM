# Словарь — изменяемая коллекция пар ключ–значение.
d = {'a': 1, 'b': 2}
e = dict(a=1, b=2)
f = {}
d['c'] = 3
d['a'] = 5
x = d['a']
ok = 'a' in d
del d['c']

# Основные методы
x = d.get('c', 0)       # 0, словарь не меняется
x = d.setdefault('c', 0) # Добавляет отсутствующий ключ
k = d.keys()           # Ключи
v = d.values()         # Значения
p = d.items()          # Пары
d.update({'a': 7})     # Добавить или заменить
x = d.pop('a')         # Удалить и вернуть значение
pair = d.popitem()     # Последняя пара
b = d.copy()           # Поверхностная копия
a = dict.fromkeys(['a', 'b'], 0)
for k, v in d.items():
    print(k, v)
d.clear()
