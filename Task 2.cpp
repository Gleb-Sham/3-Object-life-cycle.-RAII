#include <iostream>
#include <stdexcept>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;
    size_t count;

public:
    smart_array(size_t initial_capacity) : capacity(initial_capacity), count(0) {
        data = new int[capacity];
        size = 0;
    }

    smart_array(const smart_array& other) : capacity(other.capacity), count(other.count), size(other.size) {
        data = new int[capacity];
        for (size_t i = 0; i < size; ++i) {
            data[i] = other.data[i];
        }
    }

    smart_array& operator=(const smart_array& other) {
        if (this != &other) {
            delete[] data;

            capacity = other.capacity;
            count = other.count;
            size = other.size;
            data = new int[capacity];

            for (size_t i = 0; i < size; ++i) {
                data[i] = other.data[i];
            }
        }
        return *this;
    }

    ~smart_array() {
        delete[] data;
    }

    void add_element(int element) {
        if (size >= capacity) {
            capacity = (capacity == 0) ? 1 : capacity * 2;
            int* new_data = new int[capacity];

            for (size_t i = 0; i < size; ++i) {
                new_data[i] = data[i];
            }

            delete[] data;
            data = new_data;
        }
        data[size++] = element;
        count++;
    }

    int get_element(size_t index) const {
        if (index >= size) {
            throw std::out_of_range("Index out of range");
        }
        return data[index];
    }

    size_t get_size() const {
        return size;
    }

    size_t get_capacity() const {
        return capacity;
    }
};

int main(int argc, char *argv[]) {
    smart_array arr(5);
    arr.add_element(1);
    arr.add_element(4);
    arr.add_element(155);

    smart_array new_array(2);
    new_array.add_element(44);
    new_array.add_element(34);

    std::cout << "Before assignment:" << std::endl;
    std::cout << "arr size: " << arr.get_size() << std::endl;
    std::cout << "new_array size: " << new_array.get_size() << std::endl;

    arr = new_array;

    std::cout << "After assignment:" << std::endl;
    std::cout << "arr size: " << arr.get_size() << std::endl;
    for (size_t i = 0; i < arr.get_size(); ++i) {
        std::cout << "arr[" << i << "] = " << arr.get_element(i) << std::endl;
    }

    return EXIT_SUCCESS;
}