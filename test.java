public interface Shape {
    int getArea();
}

public class Rectangle implements Shape {
    // code
}

public class Square implements Shape {
    // code
}

// Client logic no longer assumes specific setter behavior
public class Client {
    public void printArea(Shape s) {
        System.out.println("Area: " + s.getArea());
    }
}