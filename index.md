## Deep Interview Questions

### 1. Explain the complete system architecture.

Answer:

> The app is a Next.js full-stack app. Better Auth handles GitHub OAuth and stores the user's GitHub access token. Prisma/Postgres stores connected repositories and reviews. When a user connects a repo, the app saves it in DB, creates a GitHub webhook, and triggers Inngest to index the codebase into Pinecone. Later, when GitHub sends a pull request webhook, the app queues an Inngest review job. That job fetches the PR diff, retrieves relevant code context from Pinecone, generates an AI review, posts it as a GitHub PR comment, and saves it in the database.

### 2. Why did you use webhooks instead of polling GitHub?

Answer:

> Webhooks are event-driven. GitHub notifies my app immediately when a pull request is opened or updated. Polling would require repeatedly calling GitHub APIs, which is slower, wasteful, and can hit rate limits.

### 3. Why did you use Inngest?

Answer:

> AI review is slow and can fail due to external APIs. I used Inngest to move that work out of the webhook request, split it into durable steps, and make retries/debugging easier. The webhook only queues the event, while Inngest handles fetch PR data, retrieve context, generate review, post comment, and save review.

### 4. How does repo connection work?

Answer:

> The user signs in with GitHub, selects a repo, and the server action validates the session. It creates a GitHub webhook for pull request events, stores the repository in the database with the user's id, and sends an Inngest event to index the repo codebase.

### 5. Where is the GitHub access token stored and how is it used?

Answer:

> Better Auth stores provider account data in the Account table. The GitHub access token is read on the server only. I use it with Octokit to list repos, create/delete webhooks, fetch PR diffs, fetch repo files, and post PR comments.

### 6. How is the pull request diff fetched?

Answer:

> I use Octokit's pull request API. A normal `pulls.get` call gives metadata like title and body. Calling it with `mediaType: { format: "diff" }` returns the actual changed lines, which are passed into the AI prompt.

### 7. Why do you fetch both PR metadata and diff?

Answer:

> Metadata gives context about what the PR is trying to do, like title and description. The diff gives the actual code changes. The AI needs both: intent from metadata and implementation details from the diff.

### 8. How does RAG work in this project?

Answer:

> When a repo is connected, relevant source files are fetched, embedded, and stored in Pinecone with repo metadata. During PR review, I build a query from the PR title and description, retrieve relevant indexed code chunks for that repo, and include those chunks in the AI prompt.

### 9. Why not send the whole repository to the AI every time?

Answer:

> Sending the whole repo is expensive, slow, and can exceed model context limits. RAG lets me retrieve only the most relevant parts of the codebase for the PR, which keeps the prompt smaller and more focused.

### 10. How are reviews saved?

Answer:

> After the AI review is generated, the Inngest worker posts it as a GitHub PR comment and then creates a Review row in the database with repository id, PR number, PR title, PR URL, review text, and status.

### 11. What happens if review generation fails?

Answer:

> In the server action, errors are caught and a failed Review record can be saved with the error message. In the Inngest worker, failed steps are visible in the Inngest trace, and the workflow can be retried/debugged step by step.

### 12. Explain your Prisma relations.

Answer:

> Better Auth owns User, Session, Account, and Verification. I added Repository and Review. A User has many repositories. A Repository has many reviews. The Review table stores `repositoryId` as a foreign key to Repository. In Prisma, `reviews Review[]` is the reverse relation field, not a real DB column.

### 13. What happens when a repository is deleted from settings?

Answer:

> The server action verifies the logged-in user, finds the connected repo, gets the user's GitHub token, lists webhooks on that repo, deletes the matching webhook URL, then deletes the repository row from the database. Review rows are deleted through cascade relation.

### 14. What security checks are important here?

Answer:

> Server actions must verify the session and ownership before reading tokens or deleting data. GitHub tokens should never be exposed to the client. Webhook routes should ideally verify GitHub webhook signatures. The app should also avoid trusting only client state for connected repositories.

### 15. Why is `useState` not enough for connected repo status?

Answer:

> `useState` is only client memory and resets on refresh. Connected repo status must be persisted in the database. The UI can use temporary state for loading, but the source of truth should be DB data returned from the server.

### 16. What would you improve next?

Answer:

> I would add webhook signature verification, duplicate webhook prevention, a review history page, better AI empty-response handling, better user-facing error states, and deployment observability.
