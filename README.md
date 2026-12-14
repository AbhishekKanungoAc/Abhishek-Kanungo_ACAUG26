# AgriCarbonX

AgriCarbonX is a farmer carbon-credit application built with Spring Boot 3, Maven, Thymeleaf, MySQL, Spring Data JPA and Spring Security. It supports both session-based authentication for the Thymeleaf website and JWT authentication for stateless REST APIs.

## Technology stack

- Java 21
- Spring Boot 3.4.2 and Maven
- Thymeleaf server-rendered pages
- MySQL 8 and Spring Data JPA/Hibernate
- Spring Security and BCrypt password hashing
- JJWT 0.13.0 for signed JWT access tokens
- Jakarta Bean Validation

## Database design (4 tables)

1. `users` — Admin and Farmer accounts, profile fields and embedded bank-detail columns.
2. `applications` — farmer carbon-credit applications.
3. `payments` — payment record for an approved application.
4. `settings` — application credit-rate setting.

The application has two domain roles: `ADMIN` and `FARMER`; `FARMER` is the project-specific equivalent of the generic `USER` role in the team requirements. The `User` to `CarbonApplication` relationship is one-to-many. A `CarbonApplication` has at most one `Payment` (one-to-one), enforced by a unique `application_id` in `payments`.

`BankDetails` is an `@Embeddable` value object stored in the `users` table. This keeps the database within the required four-table scope while retaining the farmer bank-detail fields.

## Important: use demo data only

The included SQL script contains synthetic demo accounts and sample applications. Do not enter real Aadhaar, bank-account or payment information into a classroom/demo database. Change the demo passwords before using the app outside a local evaluation environment.

## Setup

### 1. Requirements

- JDK 21 (the project target)
- Maven 3.9 or later
- MySQL Server 8
- Eclipse IDE or another Java IDE
- Postman for REST API testing

### 2. Create the database and sample data

In MySQL Workbench:

1. Open `database/agricarbonx.sql`.
2. Execute the complete script.
3. Confirm that schema `agricarbonx` contains the four tables: `users`, `applications`, `payments`, and `settings`.

Demo login accounts:

| Role | Email | Password |
|---|---|---|
| Admin | `admin@agricarbonx.demo` | `DemoAdmin@123` |
| Farmer | `farmer@agricarbonx.demo` | `DemoFarmer@123` |

These are classroom-only demo credentials. Change them before any wider use.

### 3. Configure local environment variables

The project intentionally does not store database or JWT secrets in source control. In a PowerShell window, set the variables for the current terminal session (replace the database password locally; never paste it into chat or commit it):

```powershell
$env:DB_USERNAME = "root"
$env:DB_PASSWORD = "YOUR_LOCAL_MYSQL_PASSWORD"
$env:JWT_SECRET = [Convert]::ToBase64String([Security.Cryptography.RandomNumberGenerator]::GetBytes(32))
```

If you want the application to create an initial Admin account automatically instead of importing the demo Admin row, also set:

```powershell
$env:ADMIN_EMAIL = "admin@your-demo.local"
$env:ADMIN_PASSWORD = "A_NEW_STRONG_LOCAL_PASSWORD"
```

**For Eclipse:** open **Run → Run Configurations → Java Application → AgriCarbonXApplication → Environment**. Add `DB_USERNAME`, `DB_PASSWORD` and `JWT_SECRET` there (and `ADMIN_EMAIL` / `ADMIN_PASSWORD` only if using automatic Admin creation), then click **Apply → Run**. Alternatively, start Eclipse from the same PowerShell window after setting `$env:` variables. Variables set with Windows `setx` apply to newly opened applications, so restart Eclipse after using `setx`. The SQL demo Admin account is already present if you imported the supplied SQL file, so bootstrap variables are optional.

### 4. Open and run in Eclipse

1. Extract the project ZIP.
2. In Eclipse choose **File → Import → Maven → Existing Maven Projects**.
3. Select the extracted `AgriCarbonX` root folder (the folder containing the single root `pom.xml`).
4. Click **Finish** and wait for Maven dependencies to resolve.
5. Right-click the project → **Maven → Update Project**.
6. Run **Maven → Update Project** if Eclipse shows dependency errors.
7. Run `com.agricarbonx.AgriCarbonXApplication` as **Java Application**.
8. Open `http://localhost:8080`.

From a terminal opened in the folder containing `pom.xml`, you can also run:

```bash
mvn clean package
mvn spring-boot:run
```

### 5. Existing database migration

If you already have the earlier five-table version of AgriCarbonX with a separate `bank_details` table, back up your database first. Then run `database/migrate-bank-details-to-users.sql` exactly once to copy bank fields into `users` and remove the old `bank_details` table. Do not run this migration on a fresh database created from `database/agricarbonx.sql`.

## Main website features

### Farmer

- Register and log in.
- Calculate estimated carbon-credit points and amount.
- Submit an application.
- View and search own applications.
- Edit or delete an application only while it is pending and unpaid.
- View payment history and profile; update profile details.

### Admin

- View dashboard and all applications.
- Approve or reject pending applications.
- Record payment only for approved and unpaid applications.
- Manage credit rate.
- Search and list farmers.
- Create and edit farmer accounts.
- Delete a farmer only if no application history exists; otherwise deactivate the account to preserve records.
- Activate/deactivate farmer accounts. Inactive accounts cannot log in or use JWT APIs.

## Business rules

- New registrations always receive the `FARMER` role; public registration cannot create an Admin.
- Only pending applications can be reviewed or edited.
- Only pending and unpaid applications can be deleted.
- Only approved and unpaid applications can be marked as paid.
- Each application can have at most one payment.
- Credit points are calculated using the crop and soil factors in `CreditServiceImpl`; the amount is calculated using the current configured rate.
- Farmers can access only their own applications and payments.

## Security design

- Thymeleaf browser pages use Spring Security form login and server-side sessions.
- REST endpoints under `/api/**` use stateless JWT authentication.
- `POST /api/auth/login` authenticates credentials with Spring Security and returns a signed Bearer token.
- `JwtAuthenticationFilter` validates the signature and expiry on each protected API request and reloads the user from MySQL.
- Roles are checked by the API security chain (`ADMIN` and `FARMER`) and the website security chain (`/admin/**` and `/farmer/**`).
- Passwords are stored using BCrypt hashes.
- API logout is client-side token removal: because JWT access tokens are stateless, this project does not maintain a token blacklist. Tokens expire after 24 hours. Website logout invalidates the server-side session.

## REST API summary

Base URL: `http://localhost:8080`

| Method | Endpoint | Access | Purpose |
|---|---|---|---|
| POST | `/api/auth/login` | Public | Authenticate and receive JWT |
| POST | `/api/auth/logout` | Authenticated | Logout instruction; client discards token |
| GET | `/api/farmer/applications` | FARMER | List own applications |
| POST | `/api/farmer/applications` | FARMER | Create own application |
| GET | `/api/farmer/applications/{id}` | FARMER | Read own application |
| PUT | `/api/farmer/applications/{id}` | FARMER | Update own pending application |
| DELETE | `/api/farmer/applications/{id}` | FARMER | Delete own pending application |
| GET | `/api/admin/applications` | ADMIN | List all applications |
| GET | `/api/admin/applications/{id}` | ADMIN | Read any application |
| PUT | `/api/admin/applications/{id}/review` | ADMIN | Approve/reject pending application |
| DELETE | `/api/admin/applications/{id}` | ADMIN | Delete pending application |

Send the token in the `Authorization` header:

```http
Authorization: Bearer YOUR_JWT_TOKEN
```

Import `postman/AgriCarbonX.postman_collection.json` into Postman. Set `baseUrl` to `http://localhost:8080`, run the Admin or Farmer login request, and the collection saves the returned token for subsequent requests.

## Layered architecture

- `controller` — Thymeleaf page controllers.
- `api` — REST controllers and JSON exception handling.
- `service` / `service.impl` — business rules and transactional operations.
- `repository` — Spring Data JPA database access.
- `entity` — JPA entities and relationships.
- `dto` — request/response objects and validation.
- `config` — Spring Security, JWT, web configuration and data seeding.
- `templates` — Thymeleaf pages.
- `static` — CSS and static assets.

## Deliverables

- Source code: this project folder / Git repository.
- Database script: `database/agricarbonx.sql`.
- Existing-database migration: `database/migrate-bank-details-to-users.sql`.
- Postman collection: `postman/AgriCarbonX.postman_collection.json`.
- Demo and viva: use the architecture and API summary above as the walkthrough outline.

## Current limitations

- Contact form currently displays a confirmation but does not persist messages or send email.
- Profile photo upload is not implemented even though multipart settings are present.
- JWT logout does not revoke a token already issued; the client must discard it and the token expires after 24 hours.
- Run the Maven build and the Postman tests on the target machine after setting its local environment variables. This prepared source archive has not been compiled in this environment because Maven is not installed here.
