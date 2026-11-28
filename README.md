# AdaptiveForm — размерные политики и адаптивные интерфейсы (Qt Widgets)

Лабораторная работа №4 по дисциплине «Основы кроссплатформенного программирования».

Приложение — окно-анкета на `QFormLayout`, которое показывает, как `QSizePolicy`,
`addStretch()`, `setContentsMargins()` и `setSpacing()` управляют распределением
свободного места при растяжении и сжатии окна. Все адаптивные поля логируют
свой `resizeEvent()`, а кнопки «Дамп политик» и «Дамп размеров» печатают текущее
состояние компоновки в консоль.

## Требования

* Qt 5.15 или Qt 6.x (модуль `widgets`);
* компилятор с поддержкой C++17 (MSVC 2019/2022, MinGW, GCC, Clang);
* qmake (входит в Qt).

## Сборка

### Qt Creator

1. `File → Open File or Project…` → выбрать `AdaptiveForm.pro`.
2. Выбрать комплект (kit) с Qt и C++17.
3. `Build → Clean All`, затем `Build → Rebuild All` (или `Ctrl+B`).

### Командная строка (Windows, MSVC)

```bat
call "C:\Qt\6.8.3\msvc2022_64\bin\qmake.exe" AdaptiveForm.pro
nmake
```

### Командная строка (Linux/macOS, GCC/Clang)

```sh
qmake AdaptiveForm.pro
make -j4
```

## Запуск

```bat
build\AdaptiveForm.exe      :: Windows
./AdaptiveForm              :: Linux/macOS
```

В `.pro` включён `CONFIG += c++17 console`, поэтому в Windows приложение
открывает консоль — именно в неё (`stderr`) `qDebug()` печатает журнал
`[CREATE]`, `[POLICY]`, `[RESIZE]`, `[MARGIN]`, `[TOGGLE]`, `[ACTION]`.
При запуске `.exe` двойным щелчком консоль тоже появится рядом с окном.

## Состав формы

| Поле | Виджет | Политика | Поведение |
|---|---|---|---|
| Имя | `AdaptiveLineEdit` | (Expanding, Fixed) | тянется вширь, высота фиксирована |
| Email | `AdaptiveLineEdit` | (Expanding, Fixed) | тянется вширь |
| Возраст | `AdaptiveLineEdit` + `QHBoxLayout` c `addStretch()` | (Fixed, Fixed) | короткое поле, остаток строки забирает пружина |
| Страна | `QComboBox` | (Expanding, Fixed) | тянется вширь |
| Описание | `AdaptiveTextEdit` | (Expanding, Expanding) | забирает свободное место по высоте |
| Согласие | `QCheckBox` | (Fixed, Fixed) | фиксирован по обеим осям |

## Кнопки и режимы

| Кнопка | Что делает | Что смотреть в логе |
|---|---|---|
| Компактный | `setContentsMargins(8,8,8,8)`, `setSpacing(4)` | `[MARGIN] компактный: margins=8, spacing=4` |
| Развёрнутый | `setContentsMargins(24,24,24,24)`, `setSpacing(12)` | `[MARGIN] развёрнутый: margins=24, spacing=12` |
| Описание: тянуть/фикс. | вертикальная политика описания `Expanding ⇄ Fixed` | `[TOGGLE] описание вертикально -> …` |
| Возраст: фикс./тянуть | горизонтальная политика возраста `Fixed ⇄ Expanding` | `[TOGGLE] возраст горизонтально -> …` |
| Дамп политик | печать политик всех отслеживаемых полей | блок `===== ДАМП ПОЛИТИК =====` |
| Дамп размеров | печать `width/height`, `sizeHint()`, `minimumSizeHint()` | блок `===== ДАМП РАЗМЕРОВ …` |
| OK | вывод введённых значений и закрытие окна | `[ACTION] OK: имя= …` |
| Отмена | закрытие окна | `[ACTION] Отмена` |

## Пример журнала

```
[CREATE] "Имя" (AdaptiveLineEdit)
[POLICY] "Имя" horiz -> 7
[POLICY] "Имя" vert -> 0
[MARGIN] развёрнутый: margins=24, spacing=12
[INIT] окно создано; растяните его и смотрите [RESIZE] в логе
[RESIZE] окно -> 714 x 620 | описание: 600 x 322
[RESIZE] "Имя" -> 600 x 22
[RESIZE] "Описание" -> 598 x 320
[RESIZE] "Описание" -> 628 x 611
[RESIZE] окно -> 744 x 911 | описание: 630 x 613
[POLICY] "Описание" vert -> 0
[TOGGLE] описание вертикально -> Fixed
[RESIZE] "Описание" -> 968 x 190
===== ДАМП ПОЛИТИК =====
   QLineEdit  horiz= Expanding  vert= Fixed
   QPlainTextEdit  horiz= Expanding  vert= Fixed
   QCheckBox  horiz= Fixed  vert= Fixed
========================

```

Числовые значения флагов (`horiz -> 7`, `vert -> 0`) — это `int(QSizePolicy::Policy)`:
`Fixed = 0`, `Minimum = 1`, `Maximum = 4`, `Preferred = 5`, `Expanding = 7`.

## Структура проекта

```
adaptive-form/
├── .gitignore
├── README.md
├── AdaptiveForm.pro
├── main.cpp
├── adaptivefield.h
├── adaptivefield.cpp
├── formwindow.h
└── formwindow.cpp
```

## Замечания по компоновке

* `QFormLayout` вложен в основной `QVBoxLayout` с нулевыми `contentsMargins` —
  иначе отступы складываются и получаются двойные поля по краям.
* Поле «Возраст» завёрнуто в `QHBoxLayout` с `addStretch()`: `Fixed`-виджет
  не растягивается на всю колонку формы, а пружина забирает остаток.
* Если переключить «Описание» в `Fixed` на большом окне, свободная высота
  больше не уходит в форму — её забирает строка заголовка с политикой
  `Preferred`. Это ожидаемое поведение `QSizePolicy`, а не ошибка: чтобы
  зафиксировать пустое место внизу, в конец основного layout добавляют
  `addStretch()`.
* `Q_OBJECT` в `adaptivefield.h` намеренно отсутствует: переопределение
  `resizeEvent()` — обычный виртуальный полиморфизм, метаобъект не нужен.
  В `formwindow.h` макрос обязателен, потому что там объявлены слоты.

## Репозиторий

https://github.com/Foxieshka/qt-lab4-adaptive-form
