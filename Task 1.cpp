#include <iostream>
#include <stdexcept>
#include <cstring>

class smart_array {
private:
    int* data;
    size_t size;
    size_t capacity;

    void resize() {
        size_t new_capacity = capacity * 2;
        if (new_capacity == 0) new_capacity = 1;

        int* new_data = new int[new_capacity];

        for (size_t i = 0; i < size; ++i) {
            new_data[i] = data[i];
        }

        delete[] data;
        data = new_data;
        capacity = new_capacity;
    }

public:
    explicit smart_array(size_t initial_capacity = 10) : data(nullptr), size(0), capacity(initial_capacity) {
        if (initial_capacity > 0) {
            data = new int[initial_capacity];
        }
    }

    ~smart_array() {
        delete[] data;
    }

    void add_element(int element) {
        if (size >= capacity) {
            resize();
        }
        data[size] = element;
        size++;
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

    smart_array(const smart_array&) = delete;
    smart_array& operator=(const smart_array&) = delete;
};

int main(int argc, char *argv[]) {
	try {
		smart_array arr(5);
		arr.add_element(1);
		arr.add_element(4);
		arr.add_element(155);
		arr.add_element(14);
		arr.add_element(15);

		arr.add_element(100);
		arr.add_element(200);

		std::cout << "Element at index 1: " << arr.get_element(1) << std::endl;
		std::cout << "Element at index 5: " << arr.get_element(5) << std::endl;
		std::cout << "Total size: " << arr.get_size() << std::endl;
		std::cout << "Capacity: " << arr.get_capacity() << std::endl;

		std::cout << "Trying to access invalid index" << std::endl;
		std::cout << arr.get_element(10) << std::endl;

	}
	catch (const std::exception& ex) {
		std::cout << "Error: " << ex.what() << std::endl;
	}

	return EXIT_SUCCESS;

}