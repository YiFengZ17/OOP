#include <iostream>
using namespace std;

// =======================================
// 类模板的前置声明
// =======================================
template <typename T>
class MyClass;

// =======================================
// 普通非模板友元函数的前置声明
// =======================================
void ordinaryFunction(MyClass<int>& a,
                      MyClass<double>& b);

// =======================================
// 约束模板友元函数的前置声明
// =======================================
template <typename T>
void boundFunction(MyClass<T>& obj);

// =======================================
// 类模板的定义
// =======================================
template <typename T>
class MyClass {

    // ---------------------------------------
    // 1. 普通非模板友元函数
    // (Non-template Friend Function)
    //
    // 特点：
    // - 不是函数模板
    // - 不依赖于类模板参数 T
    // - 所有类模板特化共享同一个友元函数
    // - 多对一的友元关系
    // ---------------------------------------
    friend void ordinaryFunction(MyClass<int>& a,
                                 MyClass<double>& b);

    // ---------------------------------------
    // 2. 类型绑定的非模板友元函数
    // (Type-dependent Non-template Friend)
    //
    // 特点：
    // - 不是函数模板
    // - 函数参数类型依赖于类模板参数 T
    // - 每种 T 对应一个独立的普通函数
    // - 一对一的友元关系
    // - 类内定义的隐藏友元函数（Hidden Friend）
    // ---------------------------------------
    friend void constrainedFunction(MyClass<T>& obj) {
        cout << "Type-dependent non-template friend: "
             << obj.privateData << endl;
    }

    // ---------------------------------------
    // 3. 约束模板友元函数
    // (Bound Template Friend Function)
    //
    // 特点：
    // - 友元函数是函数模板的特化
    // - 函数模板参数与类模板参数 T 绑定
    // - 只有对应类型的函数模板特化具有友元权限
    // - 一对一的友元关系
    // ---------------------------------------
    friend void boundFunction<T>(MyClass<T>& obj);

    // ---------------------------------------
    // 4. 非约束模板友元函数
    // (Unbound Template Friend Function)
    //
    // 特点：
    // - 声明整个函数模板为友元
    // - 函数模板参数 U 独立于类模板参数 T
    // - 所有函数模板特化均具有友元权限
    // - 多对多的友元关系
    // ---------------------------------------
    template <typename U>
    friend void unboundFunction(MyClass<U>& obj);

private:
    T privateData;

public:
    MyClass(T data) : privateData(data) {}
};

// =======================================
// 1. 普通非模板友元函数的定义
// =======================================
void ordinaryFunction(MyClass<int>& a,
                      MyClass<double>& b) {

    // 可以同时访问不同类模板特化的私有成员
    cout << "Non-template friend: "
         << a.privateData << ", "
         << b.privateData << endl;
}

// =======================================
// 3. 约束模板友元函数的定义
// =======================================
template <typename T>
void boundFunction(MyClass<T>& obj) {

    cout << "Bound template friend: "
         << obj.privateData << endl;

    // 尝试访问其他类型的类模板对象
    MyClass<double> other(9.99);

    // 当 T 为 int 时，下面的语句会导致编译错误
    // 当 T 为 double 时，下面的语句合法
    // cout << other.privateData << endl;
}

// =======================================
// 4. 非约束模板友元函数的定义
// =======================================
template <typename U>
void unboundFunction(MyClass<U>& obj) {

    cout << "Unbound template friend: "
         << obj.privateData << endl;

    // 可以访问其他类型的类模板对象
    MyClass<double> other(9.99);

    // 无论 U 是什么类型，下面的语句均合法
    cout << "Accessing another specialization: "
         << other.privateData << endl;
}

// =======================================
// 主函数
// =======================================
int main() {

    // 创建不同类型的类模板实例
    MyClass<int> mi(42);
    MyClass<double> md(3.14);

    // ---------------------------------------
    // 1. 普通非模板友元函数调用
    // ---------------------------------------
    cout << "=== 1. Non-template Friend ===" << endl;

    ordinaryFunction(mi, md);

    // ---------------------------------------
    // 2. 类型绑定的非模板友元函数调用
    // ---------------------------------------
    cout << "\n=== 2. Type-dependent Non-template Friend ==="
         << endl;

    constrainedFunction(mi);
    constrainedFunction(md);

    // 不是函数模板，不能显式指定模板参数
    // constrainedFunction<int>(mi);  // Error

    // ---------------------------------------
    // 3. 约束模板友元函数调用
    // ---------------------------------------
    cout << "\n=== 3. Bound Template Friend ===" << endl;

    boundFunction(mi);
    boundFunction(md);

    // 可以显式指定模板参数
    // boundFunction<int>(mi);       // OK
    // boundFunction<double>(md);    // OK

    // ---------------------------------------
    // 4. 非约束模板友元函数调用
    // ---------------------------------------
    cout << "\n=== 4. Unbound Template Friend ===" << endl;

    unboundFunction(mi);
    unboundFunction(md);

    // 可以显式指定模板参数
    // unboundFunction<int>(mi);     // OK
    // unboundFunction<double>(md);  // OK

    return 0;
}