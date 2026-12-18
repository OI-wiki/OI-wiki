import java.util.Scanner;

class Main {
    static class Version1 {
// --8<-- [start:core-first]
// Version 1
public int gcd(int a, int b) {
    if (b == 0) return a;
    return gcd(b, a % b);
}

// --8<-- [end:core-first]
    }

    static class Version2 {
// --8<-- [start:core-second]
// Version 2
public int gcd(int a, int b) {
    return b == 0 ? a : gcd(b, a % b);
}
// --8<-- [end:core-second]
    }

    public static void main(String[] args) {
        Scanner in = new Scanner(System.in);
        int a = in.nextInt(), b = in.nextInt();
        int d = new Version1().gcd(a, b);
        assert d == new Version2().gcd(a, b);
        System.out.println(d);
        in.close();
    }
}
