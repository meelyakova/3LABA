#include <iostream>
#include "MutableArraySequence.h"
#include "ImmutableArraySequence.h"
#include "Stack.h"
#include "Queue.h"
#include "Deque.h"
#include "Utils.h"

using namespace std;

int square(int x) { return x * x; }
bool isEven(int x) { return x % 2 == 0; }
int sum(int a, int b) { return a + b; }

void PrintSequence(Sequence<int> *seq)
{
    cout << "Sequence: ";
    for (int i = 0; i < seq->GetLength(); i++)
        cout << (*seq)[i] << " ";
    cout << endl;
}

void PrintStack(const Stack<int> &s)
{
    cout << "Stack (bottom -> top): ";
    for (size_t i = 0; i < s.GetCount(); i++)
        cout << s.Get(i) << " ";
    cout << "\n";
}

void PrintQueue(const Queue<int> &q)
{
    cout << "Queue (front -> back): ";
    for (size_t i = 0; i < q.GetCount(); i++)
        cout << q.Get(i) << " ";
    cout << "\n";
}

void PrintDeque(const Deque<int> &d)
{
    cout << "Deque (front -> back): ";
    for (size_t i = 0; i < d.GetCount(); i++)
        cout << d.Get(i) << " ";
    cout << "\n";
}

void SequenceMenu()
{
    Sequence<int> *seq = nullptr;
    int choice;

    do
    {
        cout << "\n--- SEQUENCE ---\n";
        cout << "1. Create Mutable Sequence\n";
        cout << "2. Create Immutable Sequence\n";
        cout << "3. Append\n";
        cout << "4. Prepend\n";
        cout << "5. InsertAt\n";
        cout << "6. Print\n";
        cout << "7. GetSubSequence\n";
        cout << "8. Concat\n";
        cout << "9. Map (square)\n";
        cout << "10. Where (even)\n";
        cout << "11. Reduce (sum)\n";
        cout << "12. Primes (Range + filter)\n";
        cout << "13. Sieve of Eratosthenes\n";
        cout << "14. Prime factorize\n";
        cout << "15. Fibonacci\n";
        cout << "16. Count inversions\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
                delete seq;
                seq = new MutableArraySequence<int>();
                cout << "Mutable sequence created\n";
                break;

            case 2:
                delete seq;
                seq = new ImmutableArraySequence<int>();
                cout << "Immutable sequence created\n";
                break;

            case 3:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                int value;
                cout << "Value: ";
                cin >> value;
                Sequence<int> *newSeq = seq->Append(value);
                if (newSeq != seq)
                {
                    delete seq;
                    seq = newSeq;
                }
                break;
            }

            case 4:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                int value;
                cout << "Value: ";
                cin >> value;
                Sequence<int> *newSeq = seq->Prepend(value);
                if (newSeq != seq)
                {
                    delete seq;
                    seq = newSeq;
                }
                break;
            }

            case 5:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                int value, index;
                cout << "Value and index: ";
                cin >> value >> index;
                Sequence<int> *newSeq = seq->InsertAt(value, index);
                if (newSeq != seq)
                {
                    delete seq;
                    seq = newSeq;
                }
                break;
            }

            case 6:
                if (seq)
                    PrintSequence(seq);
                else
                    cout << "Sequence not created\n";
                break;

            case 7:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                int start, end;
                cout << "Start and end: ";
                cin >> start >> end;
                Sequence<int> *result = seq->GetSubSequence(start, end);
                PrintSequence(result);
                delete result;
                break;
            }

            case 8:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                int n;
                cout << "Size of second sequence: ";
                cin >> n;
                MutableArraySequence<int> temp;
                cout << "Enter " << n << " values: ";
                for (int i = 0; i < n; i++)
                {
                    int x;
                    cin >> x;
                    temp.Append(x);
                }
                Sequence<int> *newSeq = seq->Concat(&temp);
                if (newSeq != seq)
                {
                    delete seq;
                    seq = newSeq;
                }
                break;
            }

            case 9:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                Sequence<int> *result = seq->Map(square);
                PrintSequence(result);
                delete result;
                break;
            }

            case 10:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                Sequence<int> *result = seq->Where(isEven);
                PrintSequence(result);
                delete result;
                break;
            }

            case 11:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                cout << "Sum = " << seq->Reduce(sum, 0) << endl;
                break;
            }

            case 12:
            {
                int a, b;
                cout << "Range [a, b]: ";
                cin >> a >> b;
                Sequence<int> *r = Range<int>(a, b);
                Sequence<int> *primes = Primes(r);
                cout << "Primes: ";
                for (int i = 0; i < primes->GetLength(); i++)
                    cout << (*primes)[i] << " ";
                cout << endl;
                delete r;
                delete primes;
                break;
            }

            case 13:
            {
                int n;
                cout << "n: ";
                cin >> n;
                Sequence<int> *primes = Sieve(n);
                cout << "Primes up to " << n << ": ";
                for (int i = 0; i < primes->GetLength(); i++)
                    cout << primes->Get(i) << " ";
                cout << endl;
                delete primes;
                break;
            }

            case 14:
            {
                int n;
                cout << "n: ";
                cin >> n;
                Sequence<int> *f = PrimeFactorize(n);
                cout << n << " = ";
                for (int i = 0; i < f->GetLength(); i++)
                {
                    cout << f->Get(i);
                    if (i < f->GetLength() - 1)
                        cout << " * ";
                }
                cout << endl;
                delete f;
                break;
            }

            case 15:
            {
                int count;
                cout << "count: ";
                cin >> count;
                Sequence<int> *fib = Fibonacci(count);
                cout << "Fibonacci: ";
                for (int i = 0; i < fib->GetLength(); i++)
                    cout << fib->Get(i) << " ";
                cout << endl;
                delete fib;
                break;
            }

            case 16:
            {
                if (!seq)
                {
                    cout << "Sequence not created\n";
                    break;
                }
                cout << "Inversions: " << CountInversions(seq) << endl;
                break;
            }

            case 0:
                break;

            default:
                cout << "Invalid choice\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);

    delete seq;
}

void StackMenu()
{
    Stack<int> s;
    int choice;

    do
    {
        cout << "\n--- STACK ---\n";
        cout << "1. Push\n";
        cout << "2. Pop\n";
        cout << "3. Top\n";
        cout << "4. Print\n";
        cout << "5. Map (square)\n";
        cout << "6. Where (even)\n";
        cout << "7. Reduce (sum)\n";
        cout << "8. Contains substack\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
            {
                int value;
                cout << "Value: ";
                cin >> value;
                s.Push(value);
                break;
            }
            case 2:
                cout << "Popped: " << s.Pop() << "\n";
                break;
            case 3:
                cout << "Top: " << s.Top() << "\n";
                break;
            case 4:
                PrintStack(s);
                break;
            case 5:
            {
                Stack<int> *r = s.Map(square);
                PrintStack(*r);
                delete r;
                break;
            }
            case 6:
            {
                Stack<int> *r = s.Where(isEven);
                PrintStack(*r);
                delete r;
                break;
            }
            case 7:
                cout << "Sum = " << s.Reduce(sum, 0) << "\n";
                break;
            case 8:
            {
                int n;
                cout << "Substack size: ";
                cin >> n;
                Stack<int> sub;
                cout << "Enter " << n << " values: ";
                for (int i = 0; i < n; i++)
                {
                    int x;
                    cin >> x;
                    sub.Push(x);
                }
                cout << (s.ContainsSubStack(&sub) ? "Found\n" : "Not found\n");
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void QueueMenu()
{
    Queue<int> q;
    int choice;

    do
    {
        cout << "\n--- QUEUE ---\n";
        cout << "1. Enqueue\n";
        cout << "2. Dequeue\n";
        cout << "3. Front\n";
        cout << "4. Print\n";
        cout << "5. Map (square)\n";
        cout << "6. Where (even)\n";
        cout << "7. Reduce (sum)\n";
        cout << "8. Split (even/odd)\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
            {
                int value;
                cout << "Value: ";
                cin >> value;
                q.Enqueue(value);
                break;
            }
            case 2:
                cout << "Dequeued: " << q.Dequeue() << "\n";
                break;
            case 3:
                cout << "Front: " << q.Front() << "\n";
                break;
            case 4:
                PrintQueue(q);
                break;
            case 5:
            {
                Queue<int> *r = q.Map(square);
                PrintQueue(*r);
                delete r;
                break;
            }
            case 6:
            {
                Queue<int> *r = q.Where(isEven);
                PrintQueue(*r);
                delete r;
                break;
            }
            case 7:
                cout << "Sum = " << q.Reduce(sum, 0) << "\n";
                break;
            case 8:
            {
                Queue<int> *evens = nullptr;
                Queue<int> *odds = nullptr;
                q.Split(isEven, evens, odds);
                cout << "Evens: ";
                PrintQueue(*evens);
                cout << "Odds:  ";
                PrintQueue(*odds);
                delete evens;
                delete odds;
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

void DequeMenu()
{
    Deque<int> d;
    int choice;

    do
    {
        cout << "\n--- DEQUE ---\n";
        cout << "1. PushFront\n";
        cout << "2. PushBack\n";
        cout << "3. PopFront\n";
        cout << "4. PopBack\n";
        cout << "5. Front / Back\n";
        cout << "6. Print\n";
        cout << "7. Sort\n";
        cout << "8. Map (square)\n";
        cout << "9. Where (even)\n";
        cout << "0. Back\n";
        cout << "Choice: ";
        cin >> choice;

        try
        {
            switch (choice)
            {
            case 1:
            {
                int value;
                cout << "Value: ";
                cin >> value;
                d.PushFront(value);
                break;
            }
            case 2:
            {
                int value;
                cout << "Value: ";
                cin >> value;
                d.PushBack(value);
                break;
            }
            case 3:
                cout << "PopFront: " << d.PopFront() << "\n";
                break;
            case 4:
                cout << "PopBack: " << d.PopBack() << "\n";
                break;
            case 5:
                cout << "Front: " << d.Front() << ", Back: " << d.Back() << "\n";
                break;
            case 6:
                PrintDeque(d);
                break;
            case 7:
                d.Sort();
                cout << "Sorted.\n";
                PrintDeque(d);
                break;
            case 8:
            {
                Deque<int> *r = d.Map(square);
                PrintDeque(*r);
                delete r;
                break;
            }
            case 9:
            {
                Deque<int> *r = d.Where(isEven);
                PrintDeque(*r);
                delete r;
                break;
            }
            case 0:
                break;
            default:
                cout << "Invalid choice\n";
            }
        }
        catch (const exception &e)
        {
            cout << "Error: " << e.what() << "\n";
        }
    } while (choice != 0);
}

int main()
{
    int choice;

    do
    {
        cout << "\n===== MAIN MENU =====\n";
        cout << "1. Sequence (lab 2)\n";
        cout << "2. Stack (lab 3)\n";
        cout << "3. Queue (lab 3)\n";
        cout << "4. Deque (lab 3)\n";
        cout << "0. Exit\n";
        cout << "Choice: ";
        cin >> choice;

        switch (choice)
        {
        case 1:
            SequenceMenu();
            break;
        case 2:
            StackMenu();
            break;
        case 3:
            QueueMenu();
            break;
        case 4:
            DequeMenu();
            break;
        case 0:
            cout << "Exit...\n";
            break;
        default:
            cout << "Invalid choice\n";
        }
    } while (choice != 0);

    return 0;
}