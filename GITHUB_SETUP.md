# GitHub submission setup

The project is prepared locally and includes a GitHub Actions workflow at `.github/workflows/ci.yml`. It has **not** been published to a GitHub account because publishing requires the team's chosen repository and account authorization.

1. One teammate creates a private GitHub repository named `CampusParkingManagement` (do not initialize it with a README, license or `.gitignore`, because those are already included here).
2. Add all four team members as collaborators.
3. Extract this project folder and open a terminal in its root.
4. Run the following commands, replacing the URL with the real repository URL:

```bash
git init
git add .
git commit -m "Complete Campus Parking Management Phase 3 prototype"
git branch -M main
git remote add origin https://github.com/YOUR-USERNAME/CampusParkingManagement.git
git push -u origin main
```

5. Each teammate should make a meaningful commit for their actual work. See `CONTRIBUTIONS.md`. Avoid force-pushing directly to `main`.
6. Confirm the GitHub Actions workflow builds the project and runs CTest successfully.
7. Copy the real GitHub repository URL into the course submission.

Replace `YOUR-USERNAME` with the repository owner's GitHub username. The repository URL and collaborator access must be completed by the team.
