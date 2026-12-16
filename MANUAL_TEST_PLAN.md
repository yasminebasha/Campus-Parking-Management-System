# Manual Test Plan — Campus Parking Management System

Use a fresh data folder for each clean run. Log in with the demo administrator only for administrator actions.

| Test | Scenario | Expected result |
|---|---|---|
| AT-01 | Create a student/staff account and register a vehicle | Vehicle is saved and confirmation is displayed |
| AT-02 | Register the same plate twice, including case/spacing variations | Second registration is rejected |
| AT-03 | Request a permit, approve it as administrator, then pay as owner | Permit receives an ID, expiry date and issued status |
| AT-04 | View availability, enter with valid authorization | Available count decreases by one within the local prototype |
| AT-05 | Staff registers a visitor with valid dates | Visitor authorization is saved |
| AT-06 | Attempt entry using an expired visitor authorization | Gate denies entry |
| AT-07 | Attempt entry without valid authorization | Gate denies entry and records a violation |
| AT-08 | Issue a fine for a violation and mark it paid | Fine amount and paid status/payment date are stored |
| AT-09 | Enter using an active permit or visitor pass | Gate accepts and assigns a parking space |
| AT-10 | Attempt entry using an expired/invalid permit | Gate denies entry |
| AT-11 | Administrator searches using plate and record ID | Matching vehicle, permit, visitor, violation and fine records are displayed |

For each run, add:
- Date and tester name
- Test ID and input data
- Expected result
- Actual result
- Pass/Fail
- Screenshot or console evidence, if required by the instructor

## Security-role check
1. Log in as the default administrator.
2. Choose menu option 18 and create a Security account.
3. Log out and log in using the new Security account.
4. Confirm Security can record a violation (option 14) but cannot issue a fine (option 15) or search administrative records (option 17).
5. Log back in as administrator and issue the fine.


## Actual execution record (complete during team demonstration)

| Test | Tester | Date/time | Actual result | Pass/Fail | Evidence filename |
|---|---|---|---|---|---|
| AT-01 to AT-11 |  |  |  |  |  |

Do not mark these manual checks as passed until a teammate has performed them on the demonstration computer.
