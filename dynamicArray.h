#pragma once
#include <iostream>
#include <cmath>

template <typename T>
class Array {
    private:
        T* array;
        int size;

        class ArrayElProxy {    // прокси класс элемента массива
            private:
                Array& owner;
                int index;

                void checkRange() const {    // проверка на соответствие индекса границам
                    if (index < 0 || index >= owner.size)
                        throw std::out_of_range("out of array bounds");
                }
            public:
                ArrayElProxy (Array& owner, int index) : owner(owner), index(index) {}  // передача значений owner'а
                
                operator T() const {    // оператор неявного изменения типа, т.к. возвращаемый элемент будет не T, а прокси типа
                    checkRange();
                    return owner.array[index];
                }

                ArrayElProxy& operator=(T value) {    // присвоение через set
                    owner.set(index, value);
                    return *this;
                }
                
        }

    public:
        Array(int size) {
            if (size <= 0)
                throw std::out_of_range("size could not be less than a zero");

            this->size = size;
            this->array = new T[size];
            for (int i = 0; i < size; ++i) array[i] = 0;
        }

        ~Array() {
            delete[] array;
            array = nullptr;
        }

        Array(const Array& copied) { // задание 2: конструктор копирования
            this->size = copied.size;
            if (copied.size == 0 || copied.array == nullptr) {
                this->array = nullptr;
                return;
            }
            this->array = new T[copied.size];
            for (int i = 0; i < copied.size; ++i) this->array[i] = copied.array[i];   
        }

        void print() const {
            for (int i = 0; i < size; ++i) {
                if (i+1 < size) std::cout << array[i] << " ";
                else std::cout << array[i] << std::endl;
            }
        }

        void set(int index, T value) {
            if (index < 0 || index >= size)
                throw std::out_of_range("out of array bounds");
            if constexpr (std::is_same_v<T, int>) {
                if (value < -100 || value > 100)
                    throw std::invalid_argument("value exceeds the limits (-100 <= value <= 100)");
            }

            array[index] = value;
        }

        T get(int index) const {
            if (index < 0 || index >= size)
                throw std::out_of_range("out of array bounds");

            return array[index];
        }

        void append(T value) { // задание 3: добавление в конец
            if constexpr (std::is_same_v<T, int>)
                if (value < -100 || value > 100)
                    throw std::invalid_argument("value exceeds the limits (-100 <= value <= 100)");
            
            int newSize = size + 1;
            T* newArray = new T[newSize];

            for (int i = 0; i < size; ++i) newArray[i] = array[i];
            newArray[size] = value;

            delete[] array;
            size = newSize;
            array = newArray;
        }

        void add(const Array& added) { // задание 4: сложение и вычитание массивов
            if constexpr (std::is_same_v<T, int>) {
                if (added.size < size) {
                    for (int i = 0; i < added.size; ++i) array[i] += added.array[i];
                    return;
                }
                for (int i = 0; i < size; ++i) array[i] += added.array[i];
            } else throw std::bad_typeid("not an integer");
        }

        void sub(const Array& subtracted) {
            if constexpr (std::is_same_v<T, int>) {
                if (subtracted.size < size) {
                    for (int i = 0; i < subtracted.size; ++i) array[i] -= subtracted.array[i];
                    return;
                }
                for (int i = 0; i < size; ++i) array[i] -= subtracted.array[i];
            } else throw std::bad_typeid("not an integer");
        }

        // работает как сеттер
        // T& operator[](int index) {      // внутри такой конструкции нельзя сделать проверку как в сеттере
        //     return array[index];
        // }

        ArrayElProxy operator[](int index) {    // не константный оператор [] для присвоения через =
            return ArrayElProxy(this*, index);  // используется класс прокси элемента для реализации проверок
        }

        const T& operator[](int index) const {      //работает только как геттер
            if (index < 0 || index >= size)
                throw std::out_of_range("out of array bounds");

            return array[index];
        }

        friend std::ostream& operator<<(std::ostream& out, const Array& array) { // 3 часть, задание 2 (вывод в терминал)
            for (int i = 0; i < array.size; ++i) {
                if (i+1 < array.size) out << array[i] << " ";
                else out << array[i] << std::endl;
            }
            return out;
        }

        bool operator==(const Array other) const {    // операторы сравнения
            if (size != other.size) return false;
            for (i : array) {
                if !(array[i] == other.array[i]) return false
            }
            return true;
        }

        bool operator!=(const Array other) const {
            return !(*this == other);
        }

        Array& operator +=(const Array& other) {
            static_assert(is_arithmetic_v<T>, "arithmetic type required for +=");
            if (other.size < size) {
                for (int i = 0; i < other.size; ++i) array[i] += added.array[i];
                return *this;
            }
            for (int i = 0; i < size; ++i) array[i] += other.array[i];
            return *this;
        }
        
        Array& operator -=(const Array& other) {
            static_assert(is_arithmetic_v<T>, "arithmetic type required for -=");
            if (other.size < size) {
                for (int i = 0; i < other.size; ++i) array[i] -= added.array[i];
                return *this;
            }
            for (int i = 0; i < size; ++i) array[i] -= other.array[i];
            return *this;
        }

        Array& operator+=(T value) {
            for (int i = 0; i < size; ++i)
                array[i] += value;
            return *this;
        }

        Array& operator-=(T value) {
            for (int i = 0; i < size; ++i)
                array[i] -= value;
            return *this;
        }

        // для неконстантного Array что бы можно было менять  
        T* begin() { return array; }
        T* end() { return array + size; }

        // для константного Array типа "for (const auto& i : array)"
        const T* begin() const {return array;}
        const T* end() const {return array + size;}

        float dist(const Array& other) const { //3 часть, задание 3
            if constexpr (!std::is_same_v<T, int>) throw std::bad_typeid("not an integer");
            if (this->size != other.size) throw std::invalid_argument("different sizes");
            float distance = 0;
            for (int i = 0; i < other.size; ++i)
                distance += (this->array[i] - other[i])*(this->array[i] - other[i]);
            distance = std::sqrt(distance);
            return distance;
        }
};