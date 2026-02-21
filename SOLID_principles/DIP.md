# Dependency Inversion Principle (DIP)

> "Depend upon abstractions, not concretions." — Robert C. Martin

The **Dependency Inversion Principle (DIP)** is the fifth and final principle of SOLID. It focuses on reducing coupling between high-level policy-making modules and low-level detail-heavy modules by introducing an abstraction layer between them.

---

## What Does It Mean?

DIP consists of two key parts:

1.  **High-level modules should not depend on low-level modules.** Both should depend on abstractions.
2.  **Abstractions should not depend on details.** Details (concrete implementations) should depend on abstractions.

### DIP vs. DI vs. IoC

- **DIP (Principle):** The high-level design guideline (the "What").
- **DI (Dependency Injection):** A technique to pass dependencies to a class (the "How").
- **IoC (Inversion of Control):** The broader concept where the framework controls the flow rather than the custom code.

---

## Why Use DIP?

1.  **Flexibility:** You can swap out a database, a file system, or an API client without changing your business logic.
2.  **Testability:** High-level modules can be tested in isolation by injecting "mock" or "stub" implementations of the abstractions.
3.  **Maintainability:** Changes in low-level details don't ripple up and force changes in high-level policies.
4.  **Parallel Development:** Different teams can work on the high-level logic and low-level details simultaneously once the abstraction (interface) is defined.

---

## Common Signs of DIP Violation

- **Direct Instantiation:** Using the `new` keyword to create low-level objects inside a high-level class.
- **Rigid Hierarchy:** You cannot change a low-level component (e.g., switching from SQL to NoSQL) without rewriting your business services.
- **Leaky Abstractions:** The high-level module knows specific details about the low-level implementation (e.g., passing a SQL connection string to a generic Repository).

---

## Real-World Example (Java)

### ❌ The Problem: Violation of DIP

The `ElectricPowerSwitch` (high-level) depends directly on `LightBulb` (low-level). If we want the switch to turn on a `Fan`, we must modify the switch class.

```java
// Low-level Module
public class LightBulb {
    public void turnOn() { System.out.println("LightBulb: Bulb on..."); }
    public void turnOff() { System.out.println("LightBulb: Bulb off..."); }
}

// High-level Module
public class ElectricPowerSwitch {
    private LightBulb lightBulb; // DIRECT DEPENDENCY

    public ElectricPowerSwitch(LightBulb lightBulb) {
        this.lightBulb = lightBulb;
    }

    public void press() {
        lightBulb.turnOn();
    }
}
```

### ✅ The Solution: Following DIP

Introduce an abstraction (`Switchable`). Now both the switch and the devices depend on the interface.

```java
// Abstraction
public interface Switchable {
    void turnOn();
    void turnOff();
}

// Low-level implementations
public class LightBulb implements Switchable {
    @Override
    public void turnOn() { System.out.println("LightBulb: Bulb on..."); }
    @Override
    public void turnOff() { System.out.println("LightBulb: Bulb off..."); }
}

public class Fan implements Switchable {
    @Override
    public void turnOn() { System.out.println("Fan: Fan on..."); }
    @Override
    public void turnOff() { System.out.println("Fan: Fan off..."); }
}

// High-level Module (Now depends on Abstraction)
public class ElectricPowerSwitch {
    private final Switchable device;

    // Dependency is injected via constructor
    public ElectricPowerSwitch(Switchable device) {
        this.device = device;
    }

    public void press() {
        device.turnOn();
    }
}
```

---

## Summary

The Dependency Inversion Principle is the "glue" that holds a flexible architecture together. By ensuring that your high-level business logic is decoupled from technical details, you create a system that is easy to evolve, test, and maintain.
