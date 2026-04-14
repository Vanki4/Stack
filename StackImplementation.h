#pragma once

#include <cstdlib>
#include "Vector.h"
#include "list.h"

using ValueType = double;

// интерфейс для конкретных реализаций контейнера для стека
class IStackImplementation {
public:
    // добавление в хвост
    virtual void push(const ValueType& value) = 0;
    // удаление с хвоста
    virtual void pop() = 0;
    // посмотреть элемент в хвосте
    virtual const ValueType& top() const = 0;
    // проверка на пустоту
    virtual bool isEmpty() const = 0;
    // размер 
    virtual size_t size() const = 0;
    // виртуальный деструктор
    virtual ~IStackImplementation() = default;
    virtual IStackImplementation* clone() const = 0;
};

class VectorStack : public IStackImplementation {
        private:
                Vector vec;
        public:
                void push(const ValueType& value) override;
                void pop() override;
                const ValueType& top() const override;
                bool isEmpty() const override;
                size_t size() const override;
		IStackImplementation* clone() const override;
};

class ListStack : public IStackImplementation {
        private:
                DFlist mass;
        public:
                void push(const ValueType& value) override;
                void pop() override;
                const ValueType& top() const override;
                bool isEmpty() const override;
                size_t size() const override;
                IStackImplementation* clone() const override;
};
