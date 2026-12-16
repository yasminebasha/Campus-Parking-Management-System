# Demonstration guide

## Before the demonstration

1. Extract the project ZIP.
2. Build and run the tests using the commands in `RUN_TESTS.md`.
3. Use a clean data folder for the demo. Do not reuse real personal data.
4. Have the demo administrator credentials available. The seeded demonstration account is `admin@uni.edu` / `admin123`; change this password before presenting if your team has time to configure a new one.

## Suggested demonstration flow

1. Create a student account and log in.
2. Register a vehicle and show that registering the same plate again is rejected.
3. Request a parking permit.
4. Log in as the administrator, approve the request, and return to the student account to complete the simulated payment/issuance step.
5. Enter the vehicle at the gate and show that one parking space becomes occupied.
6. Attempt to enter the same vehicle again and show that duplicate occupancy is rejected.
7. Exit the vehicle and show that availability increases.
8. Register a staff account, create a visitor authorization, and demonstrate a valid visitor gate entry.
9. Demonstrate an unauthorized or expired visitor attempt and show the denied gate result and recorded violation.
10. Log in as Security and record a violation. Then log in as administrator, issue a fine, and demonstrate fine payment.
11. Search for a vehicle by plate and a violation by record ID.
12. Show the automated test result and the GitHub Actions workflow after the repository has been pushed.

The payment gateway, QR/barcode reader and physical barrier are simulated; do not present them as connected hardware or real payment processing.
