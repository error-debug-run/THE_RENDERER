Architecture we aregoing for :

```mermaid
flowchart TD
    A[Create Pipeline Candidate] --> B{Build Successful?}

    B -- No --> C[Return]
    B -- Yes --> D[Register]

    D --> E{Registration OK?}

    E -- No --> F[Return]
    E -- Yes --> G[Retrieve]

    G --> H[Create Scene]
    H --> I[Assign PipelineID]
    I --> J[Register Scene]
```