# Single Responsibility Principle (SRP)

> "A class should have one, and only one, reason to change." — Robert C. Martin

The **Single Responsibility Principle (SRP)** is the first of the five SOLID principles of object-oriented design. It focuses on creating highly cohesive and maintainable software components by ensuring each class or module addresses a single part of the application's functionality.

---

## What is a "Responsibility"?

In the context of SRP, a responsibility is defined as a **reason for change**. If a class performs multiple tasks that are likely to change for different reasons (e.g., business logic changes vs. persistence logic changes), it has multiple responsibilities.

### Key Concepts

- **Cohesion:** High cohesion means a class's methods and properties are closely related to its primary purpose.
- **Coupling:** High coupling occurs when a class knows too much about other parts of the system. SRP helps reduce coupling.

---

## Why Use SRP?

1.  **Maintainability:** Easier to understand and modify small, focused classes.
2.  **Testability:** Fewer dependencies make unit testing more straightforward.
3.  **Flexibility:** Changes in one area (e.g., database) don't affect unrelated areas (e.g., UI formatting).
4.  **Reduced Side Effects:** Making a change is less likely to break functionality in other parts of the class.

---

## Common Signs of SRP Violation

- **God Classes:** Classes that are hundreds or thousands of lines long.
- **Low Cohesion:** Methods within the class seem unrelated to each other.
- **Fragile Code:** Changing a small feature breaks a completely different, unrelated feature.
- **Difficult Testing:** You need to mock or set up half the system just to test one simple method.

---

## Real-World Example (Java)

### ❌ The Problem: Violation of SRP

The following `UserAccount` class has three responsibilities: managing user data, handling database persistence, and sending emails.

```java
public class UserAccount {
    private String username;
    private String email;

    public void registerUser() {
        // 1. Business Logic: Validation
        if (username == null || username.isEmpty()) {
            throw new RuntimeException("Invalid Username");
        }

        // 2. Persistence: Save to Database
        System.out.println("Saving user to database...");

        // 3. Notification: Send Email
        System.out.println("Sending welcome email to " + email + "...");
    }

    // Getters and Setters
    public String getUsername() { return username; }
    public void setUsername(String username) { this.username = username; }
    public String getEmail() { return email; }
    public void setEmail(String email) { this.email = email; }
}
```

### ✅ The Solution: Following SRP

We refactor the class by splitting it into three focused components.

```java
// 1. Data Object (Entity)
public class User {
    private String username;
    private String email;

    public User(String username, String email) {
        this.username = username;
        this.email = email;
    }

    public String getUsername() { return username; }
    public String getEmail() { return email; }
}

// 2. Persistence Layer
public class UserRepository {
    public void save(User user) {
        System.out.println("Saving " + user.getUsername() + " to database...");
    }
}

// 3. Notification Layer
public class EmailService {
    public void sendWelcomeEmail(String email) {
        System.out.println("Sending welcome email to " + email + "...");
    }
}

// Orchestrator / Service
public class UserRegistrationService {
    private final UserRepository repository = new UserRepository();
    private final EmailService emailService = new EmailService();

    public void register(User user) {
        // Validation
        if (user.getUsername() == null || user.getUsername().isEmpty()) {
            throw new RuntimeException("Invalid Username");
        }

        repository.save(user);
        emailService.sendWelcomeEmail(user.getEmail());
    }
}
```

---

## Summary

By strictly adhering to SRP, you ensure that your code is resilient to change. Each class becomes a small, reusable building block that does one thing and does it well.
