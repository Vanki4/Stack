#include "Vector.h"
#include <iostream>
#include <cstring>

Vector::Vector(const ValueType* rawArray,const size_t size,float coef) :
	_size(size),_capacity(size),_multiplicativeCoef(coef) {
	if (rawArray!=nullptr) {
		_data = new ValueType[_capacity];
		memcpy(_data,rawArray,_size*sizeof(ValueType));
	}
	else
		_data = nullptr;
}

Vector::Vector(const Vector& other) {
	_size = other._size; 
	_capacity = other._size;
	_multiplicativeCoef = other._multiplicativeCoef;
	_data = new ValueType[_capacity];
	memcpy(_data,other._data,_size*sizeof(ValueType));
}

Vector& Vector::operator=(const Vector& other) {
	if (this==&other) return *this;
	delete [] _data;
	_size = other._size;
	_capacity = other._capacity;
	_multiplicativeCoef = other._multiplicativeCoef;
	_data = new ValueType[_capacity];
	memcpy(_data,other._data,_size*sizeof(ValueType));
	return *this;
}

Vector::Vector(Vector&& other) noexcept : _size(other._size),_capacity(other._capacity),_multiplicativeCoef(other._multiplicativeCoef),_data(other._data) {
	other._size = 0;
	other._capacity = 0;
	//other._multiplicativeCoef = 0;
	other._data = nullptr;
}

Vector& Vector::operator=(Vector&& other) noexcept {
	if (this==&other) return *this;
	delete [] _data;
	_size = other._size;
	_capacity = other._capacity;
	_multiplicativeCoef = other._multiplicativeCoef;
	other._size = 0;
	other._capacity = 0;
	_data = other._data;
	other._data = nullptr;
	return *this;
}

Vector::~Vector() {
	delete [] _data;
}

void Vector::pushBack(const ValueType& value) {
	if (_size==_capacity) reserve((_size+1)*_multiplicativeCoef);
	_data[_size++] = value;
}

void Vector::pushFront(const ValueType& value) {
	if (_size==_capacity) reserve((_size+1)*_multiplicativeCoef);
	memmove(_data+1,_data,_size*sizeof(ValueType));
	_data[0] = value;
	++_size;
}

void Vector::insert(const ValueType& value,size_t pos) {
	if (pos>_size) return;
	if (pos==0) {
		pushFront(value);
		return;
	}
        if (pos==_size) {
		pushBack(value);
		return;
	}
	else if (_size==_capacity) reserve((_size+1)*_multiplicativeCoef);
	memmove(_data+pos+1,_data+pos,(_size-pos)*sizeof(ValueType));
	_data[pos] = value;
	_size++;
}

void Vector::insert(const ValueType* values,size_t size,size_t pos) {
	if (pos>_size) return;
	if (_size+size>_capacity) reserve((_size+size)*_multiplicativeCoef);
	memmove(_data+pos+size,_data+pos,(_size-pos)*sizeof(ValueType));
	memcpy(_data+pos,values,size*sizeof(ValueType));
	_size+=size;
}

void Vector::insert(const Vector& vector,size_t pos) {
	insert(vector._data,vector._size,pos);
}

void Vector::popBack() {
	if (!_size) throw std::runtime_error("Невозможно удалить из пустого вектора");
	_size--;
}

void Vector::popFront() {
	if (!_size) throw std::runtime_error("Невозможно удалить из пустого вектора");
	memmove(_data,_data+1,(_size-1)*sizeof(ValueType));
	_size--;
}

void Vector::erase(size_t pos,size_t count) {
	if (pos+count<_size) {
		memmove(_data+pos,_data+pos+count,(_size-pos-count)*sizeof(ValueType));
		_size-=count;
		return;
	}
	_size=pos;
}

void Vector::eraseBetween(size_t beginPos,size_t endPos) {
	if (endPos<_size) {
		memmove(_data+beginPos,_data+endPos,(_size-endPos)*sizeof(ValueType));
		_size-=(endPos-beginPos);
		return;
	}
	_size=beginPos;
}

size_t Vector::size() const {
	return _size;
}

size_t Vector::capacity() const {
	return _capacity;
}

double Vector::loadFactor() const {
	if (_capacity!=0) return static_cast<double>(_size)/_capacity;
	return 0;
}

ValueType& Vector::operator[](size_t inx) {
	if (inx<_size) return _data[inx];
	throw std::runtime_error("Нет такого индекса");
}

const ValueType& Vector::operator[](size_t inx) const { 
        if (inx<_size) return _data[inx];   
        throw std::runtime_error("Нет такого индекса"); 
}

long long Vector::find(const ValueType& value) const {
	for (int i = 0;i<_size;i++)
	{
		if (_data[i]==value) return static_cast<long long>(i);
	}
	return -1;
}

void Vector::reserve(size_t capacity) {
	if (capacity == 0) capacity = 1;
	if (_capacity >= capacity) return;
	_capacity = capacity;
	ValueType* newdata = new ValueType[_capacity];
	memcpy(newdata,_data,_size*sizeof(ValueType));
	delete [] _data;
	_data = newdata;
}

void Vector::shrinkToFit() {
	ValueType* newdata = new ValueType[_size];
	memcpy(newdata,_data,_size);
	delete [] _data;
	_capacity = _size;
	_data = newdata;
}

Vector::Iterator::Iterator(ValueType* ptr) : _ptr(ptr) {};

ValueType& Vector::Iterator::operator*() {
	return *_ptr;
}

const ValueType& Vector::Iterator::operator*() const {
	return *_ptr;
}

ValueType* Vector::Iterator::operator->() {
	return _ptr;
}

const ValueType* Vector::Iterator::operator->() const {
	return _ptr;
}

Vector::Iterator Vector::Iterator::operator++() {
	_ptr++;
	return *this;
}

Vector::Iterator Vector::Iterator::operator++(int) {
	Iterator tmp{_ptr};
	_ptr++;
	return tmp;
}

bool Vector::Iterator::operator==(const Iterator& other) const {
	return _ptr == other._ptr;
}

bool Vector::Iterator::operator!=(const Iterator& other) const {
	return _ptr!=other._ptr;
}

Vector::Iterator Vector::begin() {
	Iterator it{_data};
	return it;
}

Vector::Iterator Vector::end() {
	Iterator it{_data+_size};
	return it;
}


	






