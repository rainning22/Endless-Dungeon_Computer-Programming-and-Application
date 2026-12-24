#pragma once
#include <cmath>

namespace EndlessDungeonProject {
    /// @brief 二維向量：位置、速度、方向都用它
    public ref class Vector2d
    {
    public:
        float X;
        float Y;

    /// @brief 建構子：gcnew Vector2d(3, 4) 或 gcnew Vector2d() → (0, 0)
    ///
    /// ref class 不能用預設參數，所以分成兩個建構子
    public:Vector2d() : X(0), Y(0) {}
    public:Vector2d(float x, float y) : X(x), Y(y) {}

    /// @brief 向量加法：(a, b) + (c, d) = (a + c, b + d)
    ///
    /// ref class 的運算子必須是 static，參數用 handle (^)  
    /// 定義了 + 之後，+= 會自動產生
    public: static Vector2d^ operator+(Vector2d^ a, Vector2d^ b) {
        return gcnew Vector2d(a->X + b->X, a->Y + b->Y);
    }

    /// @brief 向量減法：(a, b) - (c, d) = (a - c, b - d)
    ///
    /// 定義了 - 之後，-= 會自動產生
    public: static Vector2d^ operator-(Vector2d^ a, Vector2d^ b) {
        return gcnew Vector2d(a->X - b->X, a->Y - b->Y);
    }

    /// @brief 負號：-(a, b) = (-a, -b)
    public: static Vector2d^ operator-(Vector2d^ v) {
        return gcnew Vector2d(-v->X, -v->Y);
    }

    /// @brief 乘以純量：v * k 和 k * v
    ///
    /// 定義了 * 之後，*= 會自動產生
    public: static Vector2d^ operator*(Vector2d^ v, float k) {
        return gcnew Vector2d(v->X * k, v->Y * k);
    }

    public: static Vector2d^ operator*(float k, Vector2d^ v) {
        return gcnew Vector2d(v->X * k, v->Y * k);
    }

    /// @brief 長度：sqrt(x^2 + y^2)
    public: float Length() {
        return std::sqrt(X * X + Y * Y);
    }

    /// @brief 逆時針旋轉 degree 度，回傳新向量（原向量不變）
    public: Vector2d^ Rotate(float degree) {
        float rad = degree * (float)System::Math::PI / 180.0f;   // 角度轉弧度
        float c = std::cos(rad);
        float s = std::sin(rad);
        // 旋轉矩陣：[cos -sin] [x]
        //           [sin  cos] [y]
        return gcnew Vector2d(X * c - Y * s, X * s + Y * c);
    }

    /// @brief 單位向量：方向不變，長度變成 1
    ///
    /// 零向量沒有方向，直接回傳 (0, 0)
    public: Vector2d^ Normalized() {
        float len = Length();
        if (len == 0) {
            return gcnew Vector2d(0, 0);
        }
        return gcnew Vector2d(X / len, Y / len);
    }
    };
}