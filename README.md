[![Language](https://img.shields.io/badge/language-C-blue.svg)](https://en.wikipedia.org/wiki/C_(programming_language))

[![GitHub forks](https://img.shields.io/github/forks/NikolayNetreba/Task7)](https://github.com/NikolayNetreba/Task7/network/members)
[![GitHub stars](https://img.shields.io/github/stars/NikolayNetreba/Task7)](https://github.com/NikolayNetreba/Task7/stargazers)
[![GitHub pull requests](https://img.shields.io/github/issues-pr/NikolayNetreba/Task7)](https://github.com/NikolayNetreba/Task7/pulls)
[![GitHub last commit](https://img.shields.io/github/last-commit/NikolayNetreba/Task7)](https://github.com/NikolayNetreba/Task7/commits/main)

# Дифференциатор

![.](images/image.png)

# Постановка задачи:
- :white_check_mark: Спарсить уравнение в бинарное дерево
- :white_check_mark: Продифференцировать в точке, разложить в тейлора
- :white_check_mark: Распечатка в латех + построить графики при помощи gnuplot

# Общая архитектура
```DIFF
.
|
├── include
|   ├── diff.h
|   ├── dump.h
|   ├── fold_constants.h
|   ├── parser.h
|   ├── tree.h
|   ├── taylor.h
|   └── tex.h
|
├── obj
|
├── src
|   ├── diff.cpp
|   ├── dump.cpp
|   ├── fold_constants.cpp
|   ├── parser.cpp
|   ├── tree.cpp
|   ├── taylor.cpp
|   ├── main.cpp
|   └── tex.cpp
|
├── dump
|
├── diff.pdf
└── Makefile
```

# Компиляция и запуск
- Можно скомпилировать используя makefile - make.
- И запустить -./diff

# Фичи
- **Решает письмак по матану лучше тебя**
- **Строит дерево в graphvis**
- **DSL**
- **Рекурсивый парсер грамматики**
- **Генерит pdf с подробным взятием производной**
- **После прочтения pdf вы обязательно почувствуете ностальгию**
- **Свертка констант, оптимизация дерева**

# Грамматика парсера
```
g      : e '$'
e      : t (('+' | '-') t)*
t      : d (('*' | '/') d)*
d      : p ('^' p)*
p      : '-'? (parens | trig | var | n)

parens : '(' e ')'
trig   : func p | 'log' parens p
var    : alpha (alpha | digit | '_')*
n      : space* digit* (',' digit*)?

func   : <FUNCTIONS except log>
alpha  : [a-zA-Z]
digit  : [0-9]
space  : [ \t\n\r\v\f]
```
### Приоритет операций

| Приоритет | Операции                           | Правило |
|:---------:|------------------------------------|:-------:|
| 5         | Скобки, функции, числа, переменные  | `p`     |
| 4         | Унарный минус                      | `p`     |
| 3         | Возведение в степень               | `d`     |
| 2         | Умножение, деление                 | `t`     |
| 1         | Сложение, вычитание                | `e`     |

## Поддерживаемые математические выражения

Парсер поддерживает произвольные имена переменных и произвольное колличество переменныхж.

Имя переменной должно начинаться с латинской буквы и может содержать
буквы, цифры и символ подчёркивания (`_`).
Максимальная длина имени переменной — 127 символов.

> [!NOTE]
> Имена переменных не должны начинаться с названий
> поддерживаемых математических функций.

Примеры корректных выражений:

```text
x+y+z$
alpha*beta+gamma$
x1^2+x2^2+x3^2$
var_1*sin(var_2)$
log(2)(x+y)$
```

### Арифметические операции

| Оператор | Операция              | Пример |
|:--------:|-----------------------|--------|
| `+`      | Сложение              | `5+x`  |
| `-`      | Вычитание             | `5-x`  |
| `*`      | Умножение             | `5*x`  |
| `/`      | Деление               | `5/x`  |
| `^`      | Возведение в степень  | `5^x`  |
| `-`      | Унарный минус         | `-x`   |

### Математические функции

| Функция | Название                    | Пример       |
|:-------:|-----------------------------|--------------|
| `log`   | Логарифм                    | `log(5)(x)`  |
| `sin`   | Синус                       | `sin(x)`     |
| `cos`   | Косинус                     | `cos(x)`     |
| `tan`   | Тангенс                     | `tan(x)`     |
| `cot`   | Котангенс                   | `cot(x)`     |
| `asin`  | Арксинус                    | `asin(x)`    |
| `acos`  | Арккосинус                  | `acos(x)`    |
| `atan`  | Арктангенс                  | `atan(x)`    |
| `acot`  | Арккотангенс                | `acot(x)`    |
| `sh`    | Гиперболический синус       | `sh(x)`      |
| `ch`    | Гиперболический косинус     | `ch(x)`      |
| `th`    | Гиперболический тангенс     | `th(x)`      |
| `cth`   | Гиперболический котангенс   | `cth(x)`     |
| `ash`   | Арсинус гиперболический     | `ash(x)`     |
| `ach`   | Аркосинус гиперболический   | `ach(x)`     |
| `ath`   | Артангенс гиперболический   | `ath(x)`     |
| `acth`  | Аркотангенс гиперболический | `acth(x)`    |

### Особенности синтаксиса

- Поддерживаются вещественные числа.
- Основание логарифма задаётся первым аргументом: `log(base)(arg)`.
- Каждое входное выражение должно завершаться символом `$`.

# DSL
```cpp
#define L ((curr_node)->left)
#define R ((curr_node)->right)
#define COPY_L copy_node(L)
#define COPY_R copy_node(R)
#define COPY(node) copy_node((node))
#define DIFF(node) diff((node), diff_var_idx)

#define NUM(x) make_num(x)

#define ADD(a, b) make_op(OP_ADD, (a), (b))
#define SUB(a, b) make_op(OP_SUB, (a), (b))
#define MUL(a, b) make_op(OP_MUL, (a), (b))
#define DIV(a, b) make_op(OP_DIV, (a), (b))
#define POW(a, b) make_op(OP_POW, (a), (b))

#define FUNC(fn, arg) make_func((fn), (arg), NULL)
#define SQRT_N(x) FUNC(FUNC_SQRT, (x))

// Экспонента, логарифм и корень
#define D_EXP(x) MUL(FUNC(FUNC_EXP, COPY(x)), DIFF(x))
#define D_LN(x) MUL(DIV(NUM(1), COPY(x)), DIFF(x))
#define D_SQRT(x) MUL(DIV(NUM(1), MUL(NUM(2), SQRT_N(COPY(x)))), DIFF(x))

// Тригонометрические
#define D_SIN(x) MUL(FUNC(FUNC_COS, COPY(x)), DIFF(x))
#define D_COS(x) MUL(MUL(NUM(-1), FUNC(FUNC_SIN, COPY(x))), DIFF(x))
#define D_TAN(x) MUL(DIV(NUM(1), POW(FUNC(FUNC_COS, COPY(x)), NUM(2))), DIFF(x))
#define D_COT(x) MUL(DIV(NUM(-1), POW(FUNC(FUNC_SIN, COPY(x)), NUM(2))), DIFF(x))

// Обратные тригонометрические
#define D_ASIN(x) MUL(DIV(NUM(1), SQRT_N(SUB(NUM(1), POW(COPY(x), NUM(2))))), DIFF(x))
#define D_ACOS(x) MUL(DIV(NUM(-1), SQRT_N(SUB(NUM(1), POW(COPY(x), NUM(2))))), DIFF(x))
#define D_ATAN(x) MUL(DIV(NUM(1), ADD(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))
#define D_ACOT(x) MUL(DIV(NUM(-1), ADD(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))

// Гиперболические
#define D_SH(x) MUL(FUNC(FUNC_CH, COPY(x)), DIFF(x))
#define D_CH(x) MUL(FUNC(FUNC_SH, COPY(x)), DIFF(x))
#define D_TH(x) MUL(DIV(NUM(1), POW(FUNC(FUNC_CH, COPY(x)), NUM(2))), DIFF(x))
#define D_CTH(x) MUL(DIV(NUM(-1), POW(FUNC(FUNC_SH, COPY(x)), NUM(2))), DIFF(x))

// Обратные гиперболические
#define D_ASH(x) MUL(DIV(NUM(1), SQRT_N(ADD(POW(COPY(x), NUM(2)), NUM(1)))), DIFF(x))
#define D_ACH(x) MUL(DIV(NUM(1), SQRT_N(SUB(POW(COPY(x), NUM(2)), NUM(1)))), DIFF(x))
#define D_ATH(x) MUL(DIV(NUM(1), SUB(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))
#define D_ACTH(x) MUL(DIV(NUM(1), SUB(NUM(1), POW(COPY(x), NUM(2)))), DIFF(x))
```

# Дерево выражений, Свертка констант

## Изначальное дерево

<img src="images/fold_c_2.png" width="50%">

## После дифференцирования

<img src="images/fold_c_3.png" width="50%">

## После свертки констант

<img src="images/fold_c_4.png" width="40%">

## Вывод в Latex
![2](images/fold_c_1.png)

# Благодарности
Cпасибо [Тимофею Сидорову](https://github.com/2210223t-lang) за помощь в тестировании при разработки этого проекта

Cпасибо [Деду](https://wiki.mipt.tech/index.php/%D0%94%D0%B5%D0%B4%D0%B8%D0%BD%D1%81%D0%BA%D0%B8%D0%B9_%D0%98%D0%BB%D1%8C%D1%8F_%D0%A0%D1%83%D0%B4%D0%BE%D0%BB%D1%8C%D1%84%D0%BE%D0%B2%D0%B8%D1%87) - За победу.
