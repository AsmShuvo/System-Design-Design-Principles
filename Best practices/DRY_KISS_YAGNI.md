# Software Development Best Practices

This guide covers three fundamental principles that help developers write cleaner, more maintainable, and efficient code: **DRY**, **KISS**, and **YAGNI**.

---

## 1. DRY: Don't Repeat Yourself

> "Every piece of knowledge must have a single, unambiguous, authoritative representation within a system."

The **DRY** principle is about avoiding duplication. If you find yourself writing the same logic in multiple places, you should extract it into a single reusable component (method, class, or service).

### Why Use DRY?

- **Maintainability:** Fix a bug in one place, and it's fixed everywhere.
- **Readability:** Reduces the "noise" of repetitive code.
- **Consistency:** Ensures the same logic is applied throughout the system.

### ❌ The Problem: Code Duplication

```java
public class OrderService {
    public void processOrder(double amount) {
        // Validation logic duplicated
        if (amount < 0) {
            System.err.println("Error: Amount cannot be negative.");
            return;
        }
        System.out.println("Processing order: $" + amount);
    }

    public void refundOrder(double amount) {
        // Validation logic duplicated
        if (amount < 0) {
            System.err.println("Error: Amount cannot be negative.");
            return;
        }
        System.out.println("Refunding order: $" + amount);
    }
}
```

### ✅ The Solution: Following DRY

```java
public class OrderService {
    public void processOrder(double amount) {
        validateAmount(amount);
        System.out.println("Processing order: $" + amount);
    }

    public void refundOrder(double amount) {
        validateAmount(amount);
        System.out.println("Refunding order: $" + amount);
    }

    // Single representation of the validation logic
    private void validateAmount(double amount) {
        if (amount < 0) {
            throw new IllegalArgumentException("Amount cannot be negative.");
        }
    }
}
```

---

## 2. KISS: Keep It Simple, Stupid

> "Complexity is the enemy of reliability."

The **KISS** principle encourages developers to choose the simplest solution possible. Avoid "clever" code that is hard to read or unnecessarily complex architectures for simple problems.

### Why Use KISS?

- **Ease of Understanding:** New developers can join the project faster.
- **Fewer Bugs:** Simple code has fewer moving parts to break.
- **Better Security:** Small, simple components are easier to audit.

### ❌ The Problem: Over-Engineered Solution

```java
// Over-complicating a simple string reversal
public String reverseString(String input) {
    return IntStream.range(0, input.length())
        .map(i -> input.charAt(input.length() - i - 1))
        .mapToObj(c -> String.valueOf((char)c))
        .collect(Collectors.joining());
}
```

### ✅ The Solution: Following KISS

```java
public String reverseString(String input) {
    if (input == null) return null;
    return new StringBuilder(input).reverse().toString();
}
```

---

## 3. YAGNI: You Ain't Gonna Need It

> "Always implement things when you actually need them, never when you just foresee that you may need them."

**YAGNI** is a principle from Extreme Programming (XP). It warns against adding functionality based on future assumptions. Only build what is required for the current task.

### Why Use YAGNI?

- **Saves Time:** You don't waste hours coding features that might never be used.
- **Cleaner Codebase:** Keeps the code focused only on actual requirements.
- **Reduced Risk:** Every line of code added is a potential source of bugs and needs maintenance.

### ❌ The Problem: Over-Engineering "Just In Case"

Creating complex interfaces and abstractions because you _think_ you might need multiple implementations in the future.

```java
// Over-engineering: Creating an interface for a simple task
// when only one implementation exists and no others are planned.
public interface IMessageLogger {
    void log(String msg);
}

public class ConsoleLogger implements IMessageLogger {
    @Override
    public void log(String msg) { System.out.println(msg); }
}
```

### ✅ The Solution: Following YAGNI

Keep it simple. Don't add an interface until you actually have a second implementation or a genuine need for abstraction.

```java
public class Logger {
    public void log(String msg) {
        System.out.println(msg);
    }
}
```

---

## Summary Table

| Principle | Core Goal          | Common Violation                                      |
| :-------- | :----------------- | :---------------------------------------------------- |
| **DRY**   | Reduce Duplication | Copy-pasting logic across files.                      |
| **KISS**  | Reduce Complexity  | Using advanced libraries/patterns for basic tasks.    |
| **YAGNI** | Reduce Waste       | Adding "future-proof" features that aren't requested. |
