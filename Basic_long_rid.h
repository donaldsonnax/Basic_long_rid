#ifndef BASIC_LONG_RID_H
#define BASIC_LONG_RID_H

#include <iostream>
#include <string>
#include <algorithm>
#include <vector>
#include <stdexcept>

class Basic_long_rid {
private:
    std::string value;
    bool isNegative;

    // zero test practice
    void removeLeadingZeros() {
        size_t pos = value.find_first_not_of('0');
        if (pos != std::string::npos) {
            value = value.substr(pos);
        } else {
            value = "0";
        }
        if (value == "0") isNegative = false;
    }

    // first basic test
    bool isDigitString(const std::string& str) const {
        return !str.empty() && std::all_of(str.begin(), str.end(), ::isdigit);
    }

    // comparer module
    bool absoluteLess(const Basic_long_rid& other) const {
        if (value.length() != other.value.length()) {
            return value.length() < other.value.length();
        }
        return value < other.value;
    }

    bool absoluteGreater(const Basic_long_rid& other) const {
        if (value.length() != other.value.length()) {
            return value.length() > other.value.length();
        }
        return value > other.value;
    }

public:
    // constructors
    
    // default
    Basic_long_rid() : value("0"), isNegative(false) {}
    
    // string getter
    Basic_long_rid(const std::string& str) {
        if (str.empty()) {
            value = "0";
            isNegative = false;
        } else {
            if (str[0] == '-') {
                isNegative = true;
                value = str.substr(1);
            } else {
                isNegative = false;
                value = str;
            }
            
            if (!isDigitString(value)) {
                throw std::invalid_argument("Basic_long_rid: строка содержит недопустимые символы");
            }
            removeLeadingZeros();
        }
    }
    
    // long long getter
    Basic_long_rid(long long num) {
        if (num < 0) {
            isNegative = true;
            num = -num;
        } else {
            isNegative = false;
        }
        value = std::to_string(num);
    }
    
    // int getter
    Basic_long_rid(int num) : Basic_long_rid(static_cast<long long>(num)) {}
    
    // copyright module
    Basic_long_rid(const Basic_long_rid& other) 
        : value(other.value), isNegative(other.isNegative) {}

    // methods
    
    // converting
    std::string toString() const {
        return (isNegative && value != "0" ? "-" : "") + value;
    }
    
    // getter for absolute value
    Basic_long_rid absolute() const {
        Basic_long_rid result = *this;
        result.isNegative = false;
        return result;
    }
    
    // zero test
    bool isZero() const {
        return value == "0";
    }
    
    // size
    size_t digitCount() const {
        return value.length();
    }
    
    // getter for string
    const std::string& getValue() const {
        return value;
    }
    
    // getter-for-math
    bool getSign() const {
        return isNegative;
    }

    // basic math operations
    
    // plus
    Basic_long_rid operator+(const Basic_long_rid& other) const {
        // minus-in-plus module
        if (isNegative != other.isNegative) {
            if (isNegative) {
                Basic_long_rid temp = *this;
                temp.isNegative = false;
                return other - temp;
            } else {
                Basic_long_rid temp = other;
                temp.isNegative = false;
                return *this - temp;
            }
        }
        
        std::string result;
        int carry = 0;
        int i = value.length() - 1;
        int j = other.value.length() - 1;
        
        while (i >= 0 || j >= 0 || carry > 0) {
            int sum = carry;
            if (i >= 0) sum += value[i--] - '0';
            if (j >= 0) sum += other.value[j--] - '0';
            
            result.push_back((sum % 10) + '0');
            carry = sum / 10;
        }
        
        std::reverse(result.begin(), result.end());
        Basic_long_rid res(result);
        res.isNegative = isNegative;
        return res;
    }

    // minus
    Basic_long_rid operator-(const Basic_long_rid& other) const {
        // plus-in-minus module
        if (isNegative != other.isNegative) {
            Basic_long_rid temp = other;
            temp.isNegative = !temp.isNegative;
            return *this + temp;
        }
        
        // module comparing
        const std::string* larger = &value;
        const std::string* smaller = &other.value;
        bool resultNegative = isNegative;
        
        if (absoluteLess(other)) {
            std::swap(larger, smaller);
            resultNegative = !resultNegative;
        } else if (absoluteGreater(other)) {
            resultNegative = isNegative;
        } else {
            // equals
            return Basic_long_rid("0");
        }
        
        // realese minus
        std::string result;
        int borrow = 0;
        
        int i = larger->length() - 1;
        int j = smaller->length() - 1;
        
        while (i >= 0) {
            int digit1 = (*larger)[i] - '0' - borrow;
            int digit2 = j >= 0 ? (*smaller)[j] - '0' : 0;
            
            if (digit1 < digit2) {
                digit1 += 10;
                borrow = 1;
            } else {
                borrow = 0;
            }
            
            result.push_back((digit1 - digit2) + '0');
            i--;
            j--;
        }
        
        std::reverse(result.begin(), result.end());
        Basic_long_rid res(result);
        res.removeLeadingZeros();
        res.isNegative = resultNegative && !res.isZero();
        return res;
    }
    
    // * operator
    Basic_long_rid operator*(const Basic_long_rid& other) const {
        if (isZero() || other.isZero()) {
            return Basic_long_rid("0");
        }
        
        int len1 = value.length();
        int len2 = other.value.length();
        std::vector<int> result(len1 + len2, 0);
        
        // extra
        for (int i = len1 - 1; i >= 0; i--) {
            for (int j = len2 - 1; j >= 0; j--) {
                int mul = (value[i] - '0') * (other.value[j] - '0');
                int sum = mul + result[i + j + 1];
                
                result[i + j + 1] = sum % 10;
                result[i + j] += sum / 10;
            }
        }
        
        // Unbounding
        std::string resStr;
        for (int num : result) {
            if (!(resStr.empty() && num == 0)) {
                resStr.push_back(num + '0');
            }
        }
        
        if (resStr.empty()) resStr = "0";
        
        Basic_long_rid res(resStr);
        res.isNegative = (isNegative != other.isNegative) && !res.isZero();
        return res;
    }

    // setters
    
    Basic_long_rid& operator=(const Basic_long_rid& other) {
        if (this != &other) {
            value = other.value;
            isNegative = other.isNegative;
        }
        return *this;
    }
    
    Basic_long_rid& operator+=(const Basic_long_rid& other) {
        *this = *this + other;
        return *this;
    }
    
    Basic_long_rid& operator-=(const Basic_long_rid& other) {
        *this = *this - other;
        return *this;
    }
    
    Basic_long_rid& operator*=(const Basic_long_rid& other) {
        *this = *this * other;
        return *this;
    }

    // compare operators
    
    bool operator==(const Basic_long_rid& other) const {
        return value == other.value && isNegative == other.isNegative;
    }
    
    bool operator!=(const Basic_long_rid& other) const {
        return !(*this == other);
    }
    
    bool operator<(const Basic_long_rid& other) const {
        if (isNegative != other.isNegative) {
            return isNegative;
        }
        if (isNegative) {
            return absoluteGreater(other);
        }
        return absoluteLess(other);
    }
    
    bool operator>(const Basic_long_rid& other) const {
        return other < *this;
    }
    
    bool operator<=(const Basic_long_rid& other) const {
        return !(other < *this);
    }
    
    bool operator>=(const Basic_long_rid& other) const {
        return !(*this < other);
    }

    // input output
    
    friend std::ostream& operator<<(std::ostream& os, const Basic_long_rid& num) {
        os << num.toString();
        return os;
    }
    
    friend std::istream& operator>>(std::istream& is, Basic_long_rid& num) {
        std::string input;
        is >> input;
        num = Basic_long_rid(input);
        return is;
    }
};

#endif // BASIC_LONG_RID_H
