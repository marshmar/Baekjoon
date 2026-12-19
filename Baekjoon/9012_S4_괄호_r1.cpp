#include<iostream>
#include<string>
#include<stack>
using namespace std;

bool check(string input)
{
	stack<char> s;

	for (int i = 0; i < input.length(); i++)
	{
		if (input[i] == '(')
		{
			s.push('(');
		}
		else
		{
			if (s.size())
			{
				s.pop();
			}
			else
			{
				return false;
			}
		}
	}

	return s.size() == 0;
}

int main()
{
	int T;
	cin >> T;

	for (int i = 0; i < T; i++)
	{
		string s;
		cin >> s;

		if (check(s))
		{
			cout << "YES" << endl;
		}
		else
		{
			cout << "NO" << endl;
		}
	}
	return 0;
}