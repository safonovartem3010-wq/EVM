# try — защищённый блок, except — обработчик исключения.
try:
    x = int(input())
    print(10 / x)
except ValueError as e:
    print(e)
except ZeroDivisionError:
    print('Деление на ноль')
else:
    print('Успех')         # Если try завершился без исключения
finally:
    print('Конец')         # При выходе из конструкции

# raise — возбуждение исключения.
# raise без аргумента в except — повторное возбуждение.
class MyError(Exception):
    pass

try:
    raise MyError('Ошибка')
except MyError as e:
    print(e)

# TypeError — неподходящий тип; IndexError — неверный индекс;
# KeyError — нет ключа; FileNotFoundError — файл не найден.
# except Exception as e: — обработка обычных исключений.
