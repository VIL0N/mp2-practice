#include <stack.h>
#include <postfix_form.h>
#include "iostream"
using namespace std;
int main(){
    try {
        int st = 2; //менять для проверки
        if (st == 1)
        {
            stack<int> st(10);
            stack<int> st2(10);

            for (int i = 0; i < 10; i++) {
                st.push(i);
                st2.push(i);
            }

            while (st.isEmpty() == 0) {
                cout << st.top() << " ";
                st.pop();
            }

            st.push(10);
            if (st == st2) cout << 1 << ' ';
            else cout << 0 << '\n';
            st = st2;
            try {
                for (int i = 0; i < 20; i++) {
                    st.push(i);
                }
            }
            catch (const exception& e) {
                cout << e.what();
            }
            return 0;
        }
        if (st == 2) {
            cout << "write: \n";
            string a;
            getline(cin, a);
            postfix_form pf(a);
            stack<string> tokens = pf.getPostfix();
            cout << "Postfix: ";
            while (!tokens.isEmpty()) {
                cout << tokens.top() << ' ';
                tokens.pop();
            }
            cout << '\n';
            pf.inputValues();
            cout<<pf.calculate();
        }
    }
    catch (std::exception& e) {
        std::cout << e.what();
    }
    return 0;
}
