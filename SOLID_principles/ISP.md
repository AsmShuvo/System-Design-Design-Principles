# Interface Segregation Principle (ISP)

> "Clients should not be forced to depend upon interfaces that they do not use." — Robert C. Martin

The **Interface Segregation Principle (ISP)** is the fourth principle of SOLID. It focuses on splitting "fat" interfaces into smaller, more specific ones so that clients only need to know about the methods that are relevant to them.

---

## What Does It Mean?

ISP is about **cohesion in interfaces**. A large interface that covers many different responsibilities forces all implementing classes to provide logic for every method, even if some methods make no sense for that specific class.

By breaking down large interfaces, you ensure that:

- Classes are only coupled to the functionality they actually require.
- Changes to one part of the system don't force unrelated classes to recompile or update.

---

## Why Use ISP?

1.  **Decoupling:** Reduces dependencies between different parts of the system.
2.  **Flexibility:** Smaller interfaces are easier to implement, extend, and reuse.
3.  **Readability:** It's immediately clear what a class is capable of simply by looking at the specific interfaces it implements.
4.  **Avoids "Dummy" Code:** Prevents you from writing empty methods or throwing exceptions just to satisfy a bloated interface.

---

## Common Signs of ISP Violation

- **Fat Interfaces:** Interfaces with many unrelated methods.
- **Empty Method Bodies:** Implementing a method with `// do nothing` because the class doesn't need that functionality.
- **UnsupportedOperationException:** Throwing exceptions for methods that aren't applicable.
- **Client Confusion:** A client that only needs "Saving" functionality is forced to see "Printing," "Emailing," and "Scanning" methods on the same object.

---

## Real-World Example (Java)

### ❌ The Problem: Violation of ISP (The Fat Interface)

The `SmartDevice` interface is too broad. A simple `Printer` shouldn't be forced to implement `fax()` or `scan()`.

```java
public interface SmartDevice {
    void print();
    void fax();
    void scan();
}

public class AllInOnePrinter implements SmartDevice {
    @Override
    public void print() { System.out.println("Printing..."); }
    @Override
    public void fax() { System.out.println("Faxing..."); }
    @Override
    public void scan() { System.out.println("Scanning..."); }
}

public class EconomicPrinter implements SmartDevice {
    @Override
    public void print() { System.out.println("Printing..."); }

    @Override
    public void fax() {
        // VIOLATION: This printer can't fax!
        throw new UnsupportedOperationException("Fax not supported");
    }

    @Override
    public void scan() {
        // VIOLATION: This printer can't scan!
        throw new UnsupportedOperationException("Scan not supported");
    }
}
```

### ✅ The Solution: Following ISP

Break the large interface into focused, granular ones.

```java
// Granular Interfaces
public interface Printer {
    void print();
}

public interface Scanner {
    void scan();
}

public interface Fax {
    void fax();
}

// Specific Implementations
public class EconomicPrinter implements Printer {
    @Override
    public void print() { System.out.println("Printing..."); }
}

public class AllInOnePrinter implements Printer, Scanner, Fax {
    @Override
    public void print() { System.out.println("Printing..."); }
    @Override
    public void scan() { System.out.println("Scanning..."); }
    @Override
    public void fax() { System.out.println("Faxing..."); }
}
```

---

## Summary

The Interface Segregation Principle keeps your system lean and modular. By creating specific interfaces for specific behaviors, you protect your classes from being forced to implement logic that doesn't belong to them.
