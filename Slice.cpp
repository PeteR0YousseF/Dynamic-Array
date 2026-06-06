#include <iostream>
#include <initializer_list>
using namespace std;
template <typename T>
class Slice
{
	private:
		T* data = nullptr;
		size_t length = 0;
		size_t capacity = 0;
		bool allocate(size_t cap, bool copyElements = false)
		{
			try
			{
				T* tmp = new T[cap];
				if(copyElements == true)
				{
					for(size_t i = 0; i < length && i < cap; i++)
					{
						tmp[i] = data[i];
					}
				}
				delete[] data;
				data = tmp;
				capacity = cap;
				return true;
			}
			catch(const std::bad_alloc& e)
			{
				std::cerr << "memory allocation failed: " << e.what();
				return false;
			}
		}
	public:
		Slice(size_t capacity2, size_t length2)
		{
			if(allocate(capacity2) == true)
			{
				length = length2;
			}
		};
		Slice(std::initializer_list<T> values)
		{
			if(values.size() == 0)
			{
				if(allocate((3 * 3 + 1) / 2))
				{
					length = values.size();
				}
			}
			else
			{
				if(allocate((values.size() * 3 + 1) / 2))
				{
					length = values.size();
				}
			}
			size_t i = 0;
			for(const T& v : values)
			{
				data[i++] = v;
			}
		};
		Slice(size_t capacity2, std::initializer_list<T> values)
		{
			if(allocate(capacity2))
			{
				length = values.size();
				size_t i = 0;
				for(const T& v : values)
				{
					data[i++] = v;
				}
			}
		};
		Slice(const Slice& other)
		{
			if(allocate(other.capacity))
			{
				length = other.length;
				for(size_t i = 0; i < length; i++)
				{
					data[i] = other.data[i];	
				}
			}
			for(size_t i = 0; i < length; i++)
			{
				data[i] = other.data[i];
			}
		}
		~Slice() { delete[] data; };
//---------------------(constructor & destructor)-------------------------//
	Slice& operator =(const Slice& other)
		{
			if(this == &other) return *this;
		
			if(allocate(other.capacity))
			{
				length = other.length;
				for(size_t i = 0; i < length; i++)
				{
					data[i] = other.data[i];
				}
			}
			return *this;
		}
//---------------------(Equal operator)-------------------------//
	void append(T value)
	{
		if(length >= capacity)
		{
			allocate((length * 3 + 1) / 2, true);
		}
		data[length++] = value;
	}
	void pop_back()
	{
		if(length <= 0)
		{
			return;
		}
		for(size_t i = length; i >= 0; i--)
		{
			if(at(i) != T())
			{
				at(i) = T();
				length--;
				return;
			}
		}
	}
	bool empty()
	{
		if(length == 0)
		{
			return true;
		}
		return false;
	}
	T& at(size_t index)
	{
		 return data[index];
	}
	void clear()
	{
		length = 0;
	}
	size_t size()
	{
		return length;
	}
	size_t cap()
	{
		return capacity;
	}
	void replace(T value, int index)
	{
		if(index >= 0 && index < length)
		{
			data[index] = value;
		}
	}
	void swap(T& a, T& b)
	{
		T tmp = std::move(a);
		a = std::move(b);
		b = std::move(tmp);
	}
	size_t resize(size_t newLen)
	{
		if(newLen < capacity && newLen > length)
		{
			length = newLen;
		}
		else if(newLen > capacity)
		{
			if(allocate((newLen * 3 + 1) / 2, true))
			{
				length = newLen;
			}
		}
		return length;
	}
	size_t reserve(size_t newCap)
	{
		if(newCap == capacity) return capacity;
		if(newCap > length && newCap < capacity)
		{
			if(allocate(newCap, true)) return capacity;
		}
		if(newCap > capacity)
		{
			if(allocate(newCap, true)) return capacity;
		}
		if(allocate(newCap, true)) return capacity;
		return capacity;
	}
	void display() 
	{
		std::cout << "[";
		for(size_t i = 0; i < length; i++)
		{
		    if(at(i) != T())
		    {
    			std::cout << data[i];
    			if(i < length - 1) std::cout << ' ';
		    }
		}
		std::cout << "]\n";
	}
};
int main(void)
{
   
}
