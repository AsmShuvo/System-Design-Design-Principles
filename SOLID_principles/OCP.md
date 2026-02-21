# Open-Closed Principle (OCP)

> "Software entities (classes, modules, functions, etc.) should be open for extension, but closed for modification." — Bertrand Meyer

The **Open-Closed Principle (OCP)** is the second principle of SOLID. It encourages developers to write code in a way that allows adding new functionality without changing the existing, tested source code.

---

## What Does It Mean?

- **Open for Extension:** You should be able to extend the behavior of a module (e.g., by adding a new plugin, a new subclass, or a new implementation).
- **Closed for Modification:** Once a module is finished and tested, its source code should remain untouched.

### Core Mechanism: Abstraction

The key to achieving OCP is **Abstraction**. By depending on interfaces or abstract classes rather than concrete implementations, you create "hooks" where new behavior can be plugged in later.

---

## Why Use OCP?

1.  **Stability:** Existing code is not touched, so there is zero risk of introducing new bugs into working features.
2.  **Scalability:** Adding new features becomes a "plug-and-play" operation.
3.  **Maintainability:** Reduces the need to re-verify and re-test old code every time a requirement changes.
4.  **Decoupling:** Promotes a flexible architecture where components are loosely coupled.

---

## Common Signs of OCP Violation

- **Giant Switch/If-Else Blocks:** You find yourself adding a new `case` or `else if` to the same method every time a new type is added.
- **Shotgun Surgery:** Adding one feature requires small changes across many different files.
- **High Risk during Deployment:** You are afraid that adding a new feature might break core functionality because you have to modify the core logic.

---

## Real-World Example (Java)

### ❌ The Problem: Violation of OCP

The `AreaCalculator` class must be modified every time we add a new shape. This violates OCP because it is not "closed for modification."

```java
public class Rectangle {
    public double width;
    public double height;
}

public class Circle {
    public double radius;
}

public class AreaCalculator {
    public double calculateArea(Object shape) {
        if (shape instanceof Rectangle) {
            Rectangle r = (Rectangle) shape;
            return r.width * r.height;
        } else if (shape instanceof Circle) {
            Circle c = (Circle) shape;
            return Math.PI * Math.pow(c.radius, 2);
        }

        // Every time we add a 'Triangle', we MUST modify this class.
        return 0;
    }
}
```

### ✅ The Solution: Following OCP using Abstraction

We create a `Shape` abstraction. Now, `AreaCalculator` is "closed for modification" because it works with any class that implements `Shape`.

```java
import java.util.List;

// 1. Define the Abstraction
public interface Shape {
    double calculateArea();
}

// 2. Implement specific shapes
public class Rectangle implements Shape {
    public double width;
    public double height;
    @Override
    public double calculateArea() {
        return width * height;
    }
}

public class Circle implements Shape {
    public double radius;
    @Override
    public double calculateArea() {
        return Math.PI * Math.pow(radius, 2);
    }
}

// 3. New shapes can be added without touching existing code
public class Triangle implements Shape {
    public double base;
    public double height;
    @Override
    public double calculateArea() {
        return 0.5 * base * height;
    }
}

// 4. The Calculator is now Open for Extension but Closed for Modification
public class AreaCalculator {
    public double calculateTotalArea(List<Shape> shapes) {
        double area = 0;
        for (Shape shape : shapes) {
            area += shape.calculateArea();
        }
        return area;
    }
}
```

---

## Summary

The Open-Closed Principle allows you to build systems that grow over time without becoming fragile. By using interfaces and polymorphism, you ensure that the core logic of your application remains stable while being infinitely extendable.
