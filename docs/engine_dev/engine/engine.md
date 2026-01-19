# Game engine

### Architechture:
```mermaid
---
config:
  theme: redux
---
flowchart TB
    A["Game engine"]
    B["Registry"]

    subgraph Network
        N1["Components"]
        N2["Systems"]
    end

    subgraph Graphical
        G1["Components"]
        G2["Systems"]
    end

    subgraph Logic
        P1["Components"]
        P2["Systems"]
    end

    subgraph Simulation
        C1["Components"]
        C2["Systems"]
    end

    subgraph Games
        A1["Client"]
        A2["Server"]
    end

    A-->B
    A-->Network
    A-->Graphical
    A-->Logic
    A-->Simulation
    A1<-->A
    A2<-->A

    A@{shape: diam}
    B@{shape: docs}

    style A stroke:#000000,fill:#FFCDD2,stroke-width:2px,stroke-dasharray: 0
    style A1 stroke:#000000,fill:#b7dfe4,stroke-width:2px,stroke-dasharray: 0
    style A2 stroke:#000000,fill:#b7dfe4,stroke-width:2px,stroke-dasharray: 0
    style Games stroke:#000000,fill:#87d2dd,stroke-width:1px,stroke-dasharray: 0
```

### How it works:
Our game engine uses an Entity Component System (ECS).

ECS is a design pattern that favors Composition over Inheritance. It separates data from logic to improve performance and code flexibility.

#### The Three Pillars :
**Entities**: The "Who." A simple unique ID (e.g., Entity 42).
**Components**: The "What." Pure data structures with no logic (e.g., Position {x, y}).
**Systems**: The "How." The logic that processes groups of entities that share specific components.

These Entities, components and systems are handled by [the Registry](#Registry).

#### Example:
*! This is merely an exapmle and not the real implementation of these systems and components !*
```mermaid
---
config:
  theme: redux
---
graph LR
    subgraph "Data (Components)"
        A[Position]
        B[Velocity]
        C[Health]
    end

    subgraph "Logic (Systems)"
        S1[Movement System]
        S2[Render System]
    end

    S1 -->|Updates| A
    S1 ---|Reads| B
    S2 -->|Reads| A
    S2 ---|Requires| C
```

---

### 🗃️ The Registry

The registry is the heart of the ECS system. It serves as a central manager that orchestrates the lifecycle of **Entities**, the storage of **Components**, and the execution of **Systems**. It ensures that data is stored efficiently in memory and that logic can easily query the data it needs to process.

#### The Entities

In this implementation, an **Entity** is a lightweight wrapper around a `size_t` ID.

* **Creation:** Managed via `spawnEntity()`, which intelligently reuses IDs from `_deadEntities` to prevent ID bloat.
* **Deletion:** When `killEntity()` is called, the ID is recycled, and the Registry automatically triggers registered `erase_functions` to clean up all associated data across all component arrays.

#### The Components

Components are pure data structures stored in `rtype::utils::hybrid_array`.

* **Storage:** The Registry uses `VersionedStorage` to keep components packed together.
* **Versioning:** A `_globalCompVersion` increments every time a component is added or modified via `updateComponent`. This allows systems to implement "reactive" logic—only processing data that has actually changed since the last tick.
* **Access:** Components are indexed by the Entity ID, allowing for  lookup time.

#### The Systems

Systems are logic blocks (lambdas or function pointers) registered under specific categories (types).

* **Registration:** When using `addSystem<Components...>`, the Registry creates a wrapper that automatically fetches the correct `hybrid_array` for each requested component type.
* **Execution:** Systems are run via `runSystems(type, deltaTime)`. The Registry passes the required component arrays directly to the system, keeping the logic decoupled from the storage implementation.


Here is the documentation for the **Systems** and the **Zipper** utility, formatted to match your existing ECS technical documentation.

#### Utilities
Multiple utility object were made to work with the Registry:
- [The Zipper](zipper.md) : iterate over entitiies components
---
