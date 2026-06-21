#pragma once
#include "MutableListSequence.h"
#include "ICollection.h"
#include <stdexcept>

template <class T>
class Deque : public ICollection<T>
{
private:
    MutableListSequence<T> data;

public:
    Deque() {}

    Deque(T *items, int count) : data(items, count) {}

    Deque(const Deque<T> &other) : data(other.data) {}

    virtual ~Deque() {}

    void PushBack(T item)
    {
        data.Append(item);
    }

    void PushFront(T item)
    {
        data.Prepend(item);
    }

    T PopBack()
    {
        if (IsEmpty())
            throw std::out_of_range("Deque is empty");

        T value = data.GetLast();
        Sequence<T> *newData;

        if (data.GetLength() == 1)
        {
            newData = new MutableListSequence<T>();
        }
        else
        {
            newData = data.GetSubSequence(0, data.GetLength() - 2);
        }

        MutableListSequence<T> *list = dynamic_cast<MutableListSequence<T> *>(newData);
        data = *list;
        delete newData;
        return value;
    }

    T PopFront()
    {
        if (IsEmpty())
            throw std::out_of_range("Deque is empty");

        T value = data.GetFirst();
        Sequence<T> *newData;

        if (data.GetLength() == 1)
        {
            newData = new MutableListSequence<T>();
        }
        else
        {
            newData = data.GetSubSequence(1, data.GetLength() - 1);
        }

        MutableListSequence<T> *list = dynamic_cast<MutableListSequence<T> *>(newData);
        data = *list;
        delete newData;
        return value;
    }

    T Front() const
    {
        if (IsEmpty())
            throw std::out_of_range("Deque is empty");

        return data.GetFirst();
    }

    T Back() const
    {
        if (IsEmpty())
            throw std::out_of_range("Deque is empty");

        return data.GetLast();
    }

    bool IsEmpty() const
    {
        return data.GetLength() == 0;
    }

    int GetLength() const
    {
        return data.GetLength();
    }

    T Get(size_t index) const override
    {
        return data.Get((int)index);
    }

    size_t GetCount() const override
    {
        return (size_t)data.GetLength();
    }

    void Sort()
    {
        int n = data.GetLength();

        for (int i = 0; i < n - 1; i++)
        {
            for (int j = 0; j < n - 1 - i; j++)
            {
                if (data.Get(j) > data.Get(j + 1))
                {
                    T tmp = data.Get(j);
                    data.Set(j, data.Get(j + 1));
                    data.Set(j + 1, tmp);
                }
            }
        }
    }

    template <class T2>
    Deque<T2> *Map(T2 (*func)(T))
    {
        Sequence<T2> *mapped = data.Map(func);

        Deque<T2> *result = new Deque<T2>();

        for (int i = 0; i < mapped->GetLength(); i++)
        {
            result->PushBack(mapped->Get(i));
        }

        delete mapped;
        return result;
    }

    Deque<T> *Where(bool (*predicate)(T))
    {
        Sequence<T> *filtered = data.Where(predicate);

        Deque<T> *result = new Deque<T>();

        for (int i = 0; i < filtered->GetLength(); i++)
        {
            result->PushBack(filtered->Get(i));
        }

        delete filtered;
        return result;
    }

    template <class T2>
    T2 Reduce(T2 (*func)(T2, T), T2 start)
    {
        return data.Reduce(func, start);
    }

    Deque<T> *Concat(const Deque<T> *other) const
    {
        Deque<T> *result = new Deque<T>(*this);

        for (int i = 0; i < other->GetLength(); i++)
        {
            result->PushBack(other->Get(i));
        }

        return result;
    }

    Deque<T> *GetSubDeque(int start, int end) const
    {
        Sequence<T> *sub = data.GetSubSequence(start, end);

        Deque<T> *result = new Deque<T>();

        for (int i = 0; i < sub->GetLength(); i++)
        {
            result->PushBack(sub->Get(i));
        }

        delete sub;
        return result;
    }
};