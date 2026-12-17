# Языки программирования
## Лабораторная работа 13

**Первые шесть заданий требуется выполнить на языке С++.**
### Задание 1 **(2)**

*Запишите класс* **box** *с тремя скрытыми полями типа с плавающей
точкой:* **length**, **widht**, **height**. *Добавьте в класс инициализирующий
конструктор и метод* **volume** *для вычисления объема коробки.*

*Добавьте в класс метод* **addr** *для вывода адреса объекта и адресов всех его полей.*

*Добавьте в класс метод* **print** для вывода размеров коробки.

*Проверьте работу методов.*

---

## Решение  

```
#include <iostream>

class box {
private:
    double length;
    double width;
    double height;

public:
    box(double _length, double _width, double _height)
        : length(_length), width(_width), height(_height) {}

    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length * width * height;
}

void box::addr() {
    std::cout << "length = " << &length << std::endl;
    std::cout << "width  = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

```
#include <iostream>
#include "box.hpp"

int main() {
    box b(10, 6, 3);
    b.addr();
    b.print();
    std::cout << "volume = " << b.volume() << std::endl;
    return 0;
}
```

![Вывод](01/01.png)  

---

### Задание 2 **(2)**

*Запишите класс* **extbox**, *наследующий класс* **box**. *Добавьте в новый класс еще одно поле*
**thickness**. *Добавьте в класс инициализирующий конструктор. Переопределите метод* **volume**,
*чтобы объем коробки считался с учетом толщины.*

*Переопределите методы* **addr** и **print** *так, чтобы они работали со всеми полями класса наследника, но при этом
использовали методы класса предка.*

*Проверьте работу методов.*

---

## Решение  

```
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;

public:
    box(double _length, double _width, double _height)
        : length(_length), width(_width), height(_height) {}

    double volume();
    void addr();
    void print();
};

double box::volume() {
    return length * width * height;
}

void box::addr() {
    std::cout << "length = " << &length << std::endl;
    std::cout << "width  = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}

```

```
#include "box.hpp"

class extbox: public box {
private:
    double thickness;
public:
    extbox(double _length, double _width, double _height, double _thickness):
        box(_length, _width, _height), thickness(_thickness) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thickn = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thickn = " << thickness << std::endl;
}
```

```
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    extbox b(10, 8, 5, 1);
    b.addr();
    b.print();
    std::cout << "volume = " << b.volume() << std::endl;
    return 0;
}
```

![Вывод](02/02.png)  

---

### Задание 3 **(2)**

*Создайте по два объекта классов* **box** и **extbox** *на стеке и в куче. Выведите адреса 
самих объектов и адреса их полей. Проверьте работу метода* **volume**.
*Найдите размер объектов. Нарисуйте расположение полей объектов в памяти.*

*В отчет запишите выводы.*

---

## Решение  

```
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    box *x = new box(10, 6, 1);
    extbox *y = new extbox(10, 6, 5, 1);

    std::cout << "stack box:    &a = " << &a << ", size = " << sizeof(a) << std::endl;
    a.addr();
    std::cout << "stack extbox: &b = " << &b << ", size = " << sizeof(b) << std::endl;
    b.addr();
    std::cout << "heap box:     x  = " << x << ", size = " << sizeof(box) << std::endl;
    x->addr();
    std::cout << "heap extbox:  y  = " << y << ", size = " << sizeof(extbox) << std::endl;
    y->addr();

    std::cout << "volume a = " << a.volume() << std::endl;
    std::cout << "volume b = " << b.volume() << std::endl;
    std::cout << "volume x = " << x->volume() << std::endl;
    std::cout << "volume y = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

![Вывод](03/03.png)  

Расположение полей в памяти (каждое поле `double` занимает 8 байт, адреса растут слева направо):

```
box      (24 байта)           extbox   (32 байта)
+0   length                   +0   length      <- часть box
+8   width                    +8   width
+16  height                   +16  height
                              +24  thickness   <- поле наследника
```

Вывод:

* `box` = 24 байта (3 поля), `extbox` = 32 байта (4 поля). Размер - это сумма полей, в `extbox` сначала поля `box`, потом `thickness`

---

### Задание 4 **(2)**

*Измените создание одного из объектов* **extbox** *так, чтобы он создавался в куче через указатель на* **box**.
```
box *y = new extbox(10, 6, 3, 1);
```
*Найдите объемы коробок, используя метод* **volume**. *Проверьте, какие из методов были вызваны.*

*Как компилятор определяет из какого класса следует вызвать метод?*

*В отчет запишите выводы.*

---

## Решение  

Для проверки в методы `volume` обоих классов добавлен вывод имени вызванного метода.

```
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    box *x = new box(10, 6, 1);
    box *y = new extbox(10, 6, 5, 1);
    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "volume = " << b.volume() << std::endl;
    std::cout << "volume = " << x->volume() << std::endl;
    std::cout << "volume = " << y->volume() << std::endl;
    delete x;
    delete y;
    return 0;
}
```

```
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;

public:
    box(double _length, double _width, double _height)
        : length(_length), width(_width), height(_height) {}

    double volume();
    void addr();
    void print();
};

double box::volume() {
    std::cout << "box::volume" << std::endl;
    return length * width * height;
}

void box::addr() {
    std::cout << "length = " << &length << std::endl;
    std::cout << "width  = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

```
#pragma once
#include "box.hpp"

class extbox: public box {
private:
    double thickness;
public:
    extbox(double _length, double _width, double _height, double _thickness):
        box(_length, _width, _height), thickness(_thickness) {
    }
    double volume();
    void addr();
    void print();
};

double extbox::volume() {
    std::cout << "extbox::volume" << std::endl;
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thickn = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thickn = " << thickness << std::endl;
}
```

![Вывод](04/04.png)

Вывод:

* Для `y` вызвался `box::volume` 300 хотя объект `extbox`. Правильно было бы 96, метод не виртуальный, поэтому компилятор выбирает его по типу указателя `box*`, чтобы выбирался по объекту, метод надо сделать виртуальным

---

### Задание 5 **(2)**

*Измените класс* **box** *из предыдущего задания, сделав метод* **volume** *виртуальным.*

* *Проверьте, как изменились адреса объектов* **box** и **extbox** *и адреса их полей. 
Изменился ли размер объектов?*

* *Нарисуйте расположение полей объектов в памяти.*

* *Проверьте изменился ли вызываемый метод* **volume**.

*В отчет запишите выводы.*

---

## Решение  

```
#pragma once
#include <iostream>

class box {
protected:
    double length;
    double width;
    double height;

public:
    box(double _length, double _width, double _height)
        : length(_length), width(_width), height(_height) {}
    virtual ~box() {}

    virtual double volume();
    void addr();
    void print();
};

double box::volume() {
    std::cout << "box::volume" << std::endl;
    return length * width * height;
}

void box::addr() {
    std::cout << "length = " << &length << std::endl;
    std::cout << "width  = " << &width << std::endl;
    std::cout << "height = " << &height << std::endl;
}

void box::print() {
    std::cout << "length = " << length << std::endl;
    std::cout << "width  = " << width << std::endl;
    std::cout << "height = " << height << std::endl;
}
```

```
#pragma once
#include "box.hpp"

class extbox: public box {
private:
    double thickness;
public:
    extbox(double _length, double _width, double _height, double _thickness):
        box(_length, _width, _height), thickness(_thickness) {
    }
    double volume() override;
    void addr();
    void print();
};

double extbox::volume() {
    std::cout << "extbox::volume" << std::endl;
    return (length - 2*thickness) * (width - 2*thickness) * (height - 2*thickness);
}

void extbox::addr() {
    box::addr();
    std::cout << "thickn = " << &thickness << std::endl;
}

void extbox::print() {
    box::print();
    std::cout << "thickn = " << thickness << std::endl;
}
```

```
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    box a(10, 6, 5);
    extbox b(10, 8, 5, 1);
    box *x = new box(10, 6, 1);
    box *y = new extbox(10, 6, 5, 1);

    std::cout << "stack box:    &a = " << &a << ", size = " << sizeof(a) << std::endl;
    a.addr();
    std::cout << "stack extbox: &b = " << &b << ", size = " << sizeof(b) << std::endl;
    b.addr();
    std::cout << "heap box:     x  = " << x << ", size = " << sizeof(box) << std::endl;
    x->addr();
    std::cout << "heap extbox:  y  = " << y << ", size = " << sizeof(extbox) << std::endl;
    static_cast<extbox*>(y)->addr();

    std::cout << "volume = " << a.volume() << std::endl;
    std::cout << "volume = " << b.volume() << std::endl;
    std::cout << "volume = " << x->volume() << std::endl;
    std::cout << "volume = " << y->volume() << std::endl;

    delete x;
    delete y;
    return 0;
}
```

![Вывод](05/05.png)  
![Рисунок](05/drawing05.png)  

Вывод:

* Размер вырос на 8 байт: `box` 24 -> 32, `extbox` 32 -> 40. Появилось скрытое поле в начале объекта, поля сдвинулись на 8 байт, для `y` вызывается `extbox::volume` (96), а не `box::volume`, т.е. метод выбирается по тому, что лежит в объекте

---

### Задание 6 **(3)**

*Напишите программу, в которой будет создаваться вектор из 8 объектов классов* **box** и **extbox**. 
*В векторе должны храниться указатели на объекты различных классов. Далее требуется упорядочить коробки
в векторе по возрастанию их объема.* *После сортировки программа должна выводить размеры коробок.*

---

## Решение  

```
#include <iostream>
#include <vector>
#include <algorithm>
#include "box.hpp"
#include "extbox.hpp"

int main() {
    std::vector<box*> boxes = {new box(10, 8, 5), new box(1, 1, 1), new box(20, 10, 5), new box(8, 16, 10),
                               new extbox(10, 10, 5, 1), new extbox(30, 18, 8, 3), new extbox(10, 10, 10, 2), new extbox(8, 8, 8, 3)};
    std::sort(boxes.begin(), boxes.end(), [](box *a, box *b) {
        return a->volume() < b->volume();
    });
    for (auto b: boxes) {
        b->print();
        std::cout << "volume = " << b->volume() << std::endl;
        std::cout << "--------------------" << std::endl;
    }
    for (auto b: boxes) {
        delete b;
    }
    boxes.clear();
    return 0;
}
```

![Вывод](06/06.png)  

`volume` виртуальный, поэтому для каждой коробки считается свой объём, и сортировка верная

---

### Задание 7 **(4)**

*Запишите класс* **contents** *с полями* **price** и
**fragility**. *Добавьте в класс инициализирующий конструктор и виртуальный метод* **delivery_price**. *Реализация 
метода может быть произвольной, но при этом она должна разумно следовать из названия.*
*Добавьте метод* **addr**, *работающий как в предыдущих заданиях*.

* *Создайте класс* **package**, *унаследовав его от классов* **extbox** и **contents**.
*Добавьте в класс инициализирующий конструктор.*
*Переопределите метод* **delivery_price**, *чтобы учесть размеры коробки.*
*Переопределите метод* **addr**, *чтобы он выводил все адреса полей посылки.*

* *Создайте объект класса* **package** *в куче и на стеке. Выведите адреса полей.
Найдите размер объекта. Нарисуйте расположение полей объекта в памяти.*

* *Создайте три указателя типа* **box**, **extbox**, **contents** *и присвойте им
указатель на созданный объект типа* **package**. *Выведите адреса, хранящиеся в указателях.*

* *Поясните, какие сложности могут возникнуть с реализацией множественного наследования в эффективном компилируемом языке, таком как С++*

*В отчет запишите выводы.*

---

## Решение  


```
#pragma once
#include <iostream>

class contents {
protected:
    double price;
    double fragility;

public:
    contents(double _price, double _fragility)
        : price(_price), fragility(_fragility) {}
    virtual ~contents() {}

    virtual double delivery_price();
    void addr();
};

double contents::delivery_price() {
    return price * 0.05 + price * fragility * 0.1;
}

void contents::addr() {
    std::cout << "price  = " << &price << std::endl;
    std::cout << "fragil = " << &fragility << std::endl;
}
```

```
#pragma once
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"

class package: public extbox, public contents {
public:
    package(double _length, double _width, double _height, double _thickness,
            double _price, double _fragility):
        extbox(_length, _width, _height, _thickness),
        contents(_price, _fragility) {}

    double delivery_price() override;
    void addr() override;
};

double package::delivery_price() {
    return contents::delivery_price() + 0.01 * box::volume();
}

void package::addr() {
    extbox::addr();
    contents::addr();
}
```

```
#include <iostream>
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"
#include "package.hpp"

int main() {
    package a(10, 8, 5, 1, 1000, 0.5);
    package *p = new package(10, 8, 5, 1, 1000, 0.5);

    std::cout << "stack: &a = " << &a << ", size = " << sizeof(package) << std::endl;
    a.addr();
    std::cout << "heap:  p  = " << p << std::endl;
    p->addr();

    std::cout << "delivery_price = " << a.delivery_price() << std::endl;

    box *b = p;
    extbox *e = p;
    contents *c = p;
    std::cout << "package*:  " << p << std::endl;
    std::cout << "box*:      " << b << std::endl;
    std::cout << "extbox*:   " << e << std::endl;
    std::cout << "contents*: " << c << std::endl;
    std::cout << "delivery_price via contents* = " << c->delivery_price() << std::endl;

    delete p;
    return 0;
}
```

![Вывод](07/07.png)  

Вывод:

* Размер `package` = 40 + 24 = 64 байта. Это `extbox` и `contents` друг за другом`package*`, `box*` и `extbox*` дают один адрес, `contents*` даёт другой адрес, на 40 байт больше: `contents` лежит в объекте после `extbox`, `delivery_price` через `contents*` всё равно вызывается от `package`

---

### Задание 8 **(3)**

*Напишите программу, в которой объявите вектор из указателей типа* **box**. *Создайте несколько объектов разных типов*
**box**, **extbox**, **package** *и занесите указатели на них в вектор.
Напишите программу, которая найдет количество объектов каждого из типов в векторе.*

*В отчет запишите пояснения к работе программы.*

---

## Решение  

```
#include <iostream>
#include <vector>
#include <typeinfo>
#include "box.hpp"
#include "extbox.hpp"
#include "contents.hpp"
#include "package.hpp"

int main() {
    std::vector<box*> v = {
        new box(10, 6, 5),
        new extbox(10, 8, 5, 1),
        new package(10, 8, 5, 1, 1000, 0.5),
        new box(1, 2, 3),
        new package(20, 10, 10, 2, 500, 0.1),
        new extbox(12, 12, 12, 2),
        new package(8, 8, 8, 1, 100, 0.9),
        new box(4, 4, 4),
        new package(9, 9, 9, 1, 300, 0.2)
    };

    int n_box = 0, n_extbox = 0, n_package = 0;
    for (box *p : v) {
        if (typeid(*p) == typeid(box))
            n_box++;
        else if (typeid(*p) == typeid(extbox))
            n_extbox++;
        else if (typeid(*p) == typeid(package))
            n_package++;
    }
    std::cout << "box     = " << n_box << std::endl;
    std::cout << "extbox  = " << n_extbox << std::endl;
    std::cout << "package = " << n_package << std::endl;

    int d_extbox = 0, d_package = 0;
    for (box *p : v) {
        if (dynamic_cast<extbox*>(p)) d_extbox++;
        if (dynamic_cast<package*>(p)) d_package++;
    }
    std::cout << "dynamic_cast<extbox*>  = " << d_extbox << " (extbox + package)" << std::endl;
    std::cout << "dynamic_cast<package*> = " << d_package << std::endl;

    for (box *p : v)
        delete p;
    return 0;
}
```

![Вывод](08/08.png)  

* В вектор указатели на `box`, `extbox` и `package`, всего 9 штук, `typeid(*p)` показывает настоящий тип объекта, а не `box`, получилось `box` - 3, `extbox` - 2, `package` - 4, `dynamic_cast<extbox*>` считает и `package`, потому что он тоже `extbox` 2 + 4 = 6
