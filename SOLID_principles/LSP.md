# Liskov Substitution Principle (LSP)

> "Subtypes must be substitutable for their base types." — Barbara Liskov

The **Liskov Substitution Principle (LSP)** is the third principle of SOLID. It states that if you have a base class and a derived class, you should be able to pass an object of the derived class where the base class is expected without breaking the application's correctness.

---

## What Does It Mean?

LSP is about **Behavioral Subtyping**. It ensures that a subclass does not just inherit the signature of the base class, but also its expected behavior (its "contract").

If a program is using a base class $\text{T}$, and it is substituted by a subclass $\text{S}$, the program should still function correctly without knowing that a substitution occurred.

### Key Rules

1.  **Don't strengthen preconditions:** A subclass shouldn't require more than the base class.
2.  **Don't weaken postconditions:** A subclass shouldn't guarantee less than the base class.
3.  **Invariants must be preserved:** The internal state rules of the base class must remain true in the subclass.

---

## Why Use LSP?

1.  **Predictability:** Any subclass will behave exactly as its base class is expected to, preventing "surprise" bugs.
2.  **Robustness:** Your code becomes more stable because you don't need to add special "if-else" or "instanceof" checks for specific types.
3.  **Reusability:** Higher confidence in reusing subclasses across the system where base types are accepted.

---

## Common Signs of LSP Violation

- **UnsupportedOperationException:** A subclass implements a method from the base class by throwing an exception because it "doesn't support" that action.
- **Type Checking:** Using `instanceof` or `getClass()` to verify the specific type of an object before calling a method.
- **Empty Method Implementations:** A subclass provides an empty body for a base class method because it isn't relevant to that specific subclass.

---

## Real-World Example (Java)

### ❌ The Problem: Violation of LSP (Classic Square-Rectangle Problem)

In geometry, a Square is a Rectangle. However, in software, making `Square` inherit from `Rectangle` often violates LSP because their behaviors regarding width and height are different.

```java
public class Rectangle {
    private int width;
    private int height;

    public void setWidth(int width) { this.width = width; }
    public void setHeight(int height) { this.height = height; }
    public int getArea() { return width * height; }
}

public class Square extends Rectangle {
    @Override
    public void setWidth(int width) {
        super.setWidth(width);
        super.setHeight(width); // Breaking the expectation that only width changes
    }

    @Override
    public void setHeight(int height) {
        super.setHeight(height);
        super.setWidth(height); // Breaking the expectation that only height changes
    }
}

// The Failure Point
public class Client {
    public void testRectangle(Rectangle r) {
        r.setWidth(5);
        r.setHeight(10);
        // If 'r' is a Square, the area will be 100 instead of 50.
        // Correctness is broken!
        System.out.println("Expected Area: 50, Actual: " + r.getArea());
    }
}
```

### ✅ The Solution: Following LSP

Refactor by using a more general abstraction or keeping the classes independent if their behaviors diverge.

```java
public interface Shape {
    int getArea();
}

public class Rectangle implements Shape {
    private int width;
    private int height;

    public Rectangle(int width, int height) {
        this.width = width;
        this.height = height;
    }

    @Override
    public int getArea() { return width * height; }
}

public class Square implements Shape {
    private int side;

    public Square(int side) {
        this.side = side;
    }

    @Override
    public int getArea() { return side * side; }
}

// Client logic no longer assumes specific setter behavior
public class Client {
    public void printArea(Shape s) {
        System.out.println("Area: " + s.getArea());
    }
}
```

---

## Summary

LSP ensures that inheritance is used correctly—not just for code reuse, but according to the logical behavior of the objects. If you find yourself checking types or throwing "Not Implemented" exceptions in subclasses, you are likely violating this principle.
