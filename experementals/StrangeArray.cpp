#include <iostream>
#include <vector>
#include <memory>
#include <cstdarg>

class StrangeArray {
    private:
        void* raw_;
        void* data_;
        size_t unit_size_;
        size_t length_;

    public:
        StrangeArray(void* begin) 
            : raw_(nullptr)
        {
            data_ = static_cast<char*>(begin) + 2;

            char* meta = static_cast<char*>(begin);
            unit_size_ = *meta;
            length_ = *(meta + 1);
        }

        StrangeArray(StrangeArray &obj) {
            size_t objsize = 2 + obj.unit_size() * obj.length();

            raw_ = malloc(objsize);
            *(char*)raw_ = obj.unit_size();
            *((char*)raw_ + 1) = obj.length();
            memcpy(static_cast<char*>(raw_) + 2, obj.data(), objsize);

            this->data_ = static_cast<char*>(raw_) + 2;

            char* meta = static_cast<char*>(raw_);
            this->unit_size_ = *meta;
            this->length_ = *(meta + 1);
        }

        StrangeArray(float value) {
            raw_ = malloc(2 + sizeof(float));
            *(char*)raw_ = sizeof(float);
            *((char*)raw_ + 1) = 1;

            this->data_ = static_cast<char*>(raw_) + 2;

            *(float*)data_ = value;

            char* meta = static_cast<char*>(raw_);
            this->unit_size_ = *meta;
            this->length_ = *(meta + 1);
        }

        StrangeArray(float* values, size_t length) {
            raw_ = malloc(2 + length * (sizeof(float) + 2));
            *(char*)raw_ = sizeof(float) + 2;
            *((char*)raw_ + 1) = length;

            for (size_t i = 0; i < length; i++) {
                StrangeArray temp_arr = StrangeArray{values[i]};
                temp_arr.repr();
                int offset = (sizeof(float) + 2) * i;
                printf("%p\n", static_cast<char*>(raw_) + 2 + offset);
                memcpy(static_cast<char*>(raw_) + 2 + offset, temp_arr.raw_, sizeof(float) + 2);
            }

            this->data_ = static_cast<char*>(raw_) + 2;

            char* meta = static_cast<char*>(raw_);
            this->unit_size_ = *meta;
            this->length_ = *(meta + 1);
        }

        StrangeArray(size_t n_args, ...) {
            va_list args;
            va_start(args, n_args);

            StrangeArray xarray = va_arg(args, StrangeArray);
            xarray.repr();

            size_t array_size = 2 + (xarray.unit_size() * xarray.length());

            raw_ = malloc(2 + array_size * n_args);
            *(char*)raw_ = array_size;
            *((char*)raw_ + 1) = n_args;
            memcpy(static_cast<char*>(raw_) + 2, xarray.raw_, array_size);

            for(size_t i = 1; i < n_args; i++) {
                StrangeArray xarray = va_arg(args, StrangeArray);
                memcpy(static_cast<char*>(raw_) + 2 + array_size * i, xarray.raw_, array_size);
            }

            this->data_ = static_cast<char*>(raw_) + 2;

            char* meta = static_cast<char*>(raw_);
            this->unit_size_ = *meta;
            this->length_ = *(meta + 1);
            
            va_end(args);
        };

        ~StrangeArray() {
            free(raw_);
        }

        void* data() {
            return data_;
        }

        size_t unit_size() {
            return unit_size_;
        }

        size_t length() {
            return length_;
        }

        StrangeArray operator[](unsigned int index) {
            return StrangeArray{data_ + unit_size_ * index};
        }

        friend std::ostream& operator<<(std::ostream& os, const StrangeArray& sa);

        void repr() const {
            printf("Data: %p\n", data_);
            std::cout << "Unit Size: " << unit_size_ << std::endl;
            std::cout << "Length: " << length_ << std::endl;
        }

        void display() const {
            for (size_t i = 0; i < length_; i++) {
                this[i].repr();
            }
            
        }
};

std::ostream& operator<<(std::ostream& os, const StrangeArray& sa) {
    if (sa.unit_size_ == sizeof(float)) {
        os << *(float*)sa.data_;
    } else {
        sa.repr();
    }
    return os;
}