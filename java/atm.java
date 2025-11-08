import java.util.Scanner;

public class atm {
    // ANSI color codes
    public static final String RESET = "\u001B[0m";
    public static final String RED = "\u001B[31m";
    public static final String GREEN = "\u001B[32m";
    public static final String YELLOW = "\u001B[33m";
    public static final String CYAN = "\u001B[36m";

    public static void main(String[] args) {
        Scanner sc = new Scanner(System.in);

        final int correctPIN = 1234;
        double balance = 10000.00;
        int attempts = 0;
        final int maxAttempts = 3;

        System.out.println("========================================");
        System.out.println("        WELCOME TO UCC BANK ATM         ");
        System.out.println("========================================");

        while (attempts < maxAttempts) {
            System.out.print("\nEnter your 4-digit PIN: ");
            if (!sc.hasNextInt()) {
                System.out.println(YELLOW + "[!] Invalid input. Please enter digits only." + RESET);
                sc.next();
                attempts++;
                System.out.println("Attempts remaining: " + (maxAttempts - attempts));
                continue;
            }

            int pin = sc.nextInt();

            if (pin == correctPIN) {
                System.out.println(GREEN + "[OK] PIN accepted. Access granted." + RESET);
                break;
            } else {
                attempts++;
                System.out.println(RED + "[X] Incorrect PIN. Please try again." + RESET);
                System.out.println("Attempts remaining: " + (maxAttempts - attempts));
            }
        }

        if (attempts == maxAttempts) {
            System.out.println(RED + "[BLOCKED] Too many incorrect attempts. Your card has been blocked." + RESET);
            System.out.println("Please contact your bank for assistance.");
            sc.close();
            return;
        }

        while (true) {
            System.out.println("\n========================================");
            System.out.println("                MAIN MENU               ");
            System.out.println("========================================");
            System.out.println(" [1] Balance Inquiry");
            System.out.println(" [2] Withdraw");
            System.out.println(" [3] Deposit");
            System.out.println(" [4] Exit");
            System.out.println("========================================");
            System.out.print("Select a transaction: ");

            if (!sc.hasNextInt()) {
                System.out.println(YELLOW + "[!] Invalid input. Please select 1 - 4 only." + RESET);
                sc.next();
                continue;
            }

            int option = sc.nextInt();

            switch (option) {
                case 1:
                    System.out.printf(CYAN + "Your current balance is: P%,.2f%n" + RESET, balance);
                    break;

                case 2:
                    System.out.print("Enter amount to withdraw: P");
                    if (!sc.hasNextDouble()) {
                        System.out.println(YELLOW + "[!] Invalid input. Please enter a valid amount." + RESET);
                        sc.next();
                        break;
                    }
                    double withdrawAmount = sc.nextDouble();
                    if (withdrawAmount <= 0) {
                        System.out.println(YELLOW + "[!] Withdrawal amount must be greater than zero." + RESET);
                    } else if (withdrawAmount > balance) {
                        System.out.println(RED + "[X] Transaction failed. Insufficient funds." + RESET);
                    } else {
                        balance -= withdrawAmount;
                        System.out.printf(GREEN + "[OK] P%,.2f successfully withdrawn.%n" + RESET, withdrawAmount);
                        System.out.printf(CYAN + "Updated balance: P%,.2f%n" + RESET, balance);
                    }
                    break;

                case 3:
                    System.out.print("Enter amount to deposit: P");
                    if (!sc.hasNextDouble()) {
                        System.out.println(YELLOW + "[!] Invalid input. Please enter a valid amount." + RESET);
                        sc.next();
                        break;
                    }
                    double depositAmount = sc.nextDouble();
                    if (depositAmount <= 0) {
                        System.out.println(YELLOW + "[!] Deposit amount must be greater than zero." + RESET);
                    } else {
                        balance += depositAmount;
                        System.out.printf(GREEN + "[OK] P%,.2f successfully deposited.%n" + RESET, depositAmount);
                        System.out.printf(CYAN + "Updated balance: P%,.2f%n" + RESET, balance);
                    }
                    break;

                case 4:
                    System.out.println("\n========================================");
                    System.out.println("   Thank you for banking with UCC Bank   ");
                    System.out.println("         Please take your card           ");
                    System.out.println("========================================");
                    sc.close();
                    return;

                default:
                    System.out.println(YELLOW + "[!] Invalid option. Please choose 1 - 4 only." + RESET);
            }
        }
    }
}
