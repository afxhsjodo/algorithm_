namespace DBG {
	template <class T1, class T2>
	ostream& operator<<(ostream& os, const pair<T1, T2>& p) {
		os << "(" << p.first << ", " << p.second << ")";
		return os;
	}

	template <class T>
	ostream& operator<<(ostream& os, const vector<T>& v) {
		os << "[ ";
		for (const auto& x : v)
			os << x << ", ";
		os << "]";
		return os;
	}

	template <class A, class B>
	ostream& operator<<(ostream& os, const map<A, B>& mp) {
		os << "{ ";
		for (const auto& [k, v] : mp)
			os << k << ":" << v << ", ";
		os << "}";
		return os;
	}

	template <class T>
	void _dbg(const char* f, T t) {
		cerr << f << " = " << t << '\n';
	}

	template <class A, class... B>
	void _dbg(const char* f, A a, B... b) {
		while (*f != ',')
			cerr << *f++;
		cerr << " = " << a << ", ";
		_dbg(f + 1, b...);
	}
#define dbg(...) _dbg(#__VA_ARGS__, __VA_ARGS__)
}
using namespace DBG;