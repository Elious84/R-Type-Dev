
### 🔗 The Zipper {#Zipper}

The `Zipper` is an utility designed to solve the "Component Alignment" problem. Since entities may have some components but not others, the Zipper allows a system to iterate only over entities that possess a **complete set** of required components.

#### How it works

The [Zipper](#Zipper) takes multiple `hybrid_array` containers and provides a single iterator. It performs a parallel iteration, effectively "zipping" the arrays together.

* **Filtering:** It automatically skips indices where one or more of the requested components are missing (`std::nullopt`).
* **Access:** It returns a tuple of references to the underlying data, allowing for clean, readable loops.

#### Usage Example

In the `life_system`, the Zipper is used to pair health with its modifiers:

```cpp
// This loop only runs for entities having BOTH a health AND a regen component.
for (auto &&[hp, regen] : rtype::Zipper(hps, regens)) {
    life_regen(deltaTime, hp, regen);
}

```

#### Key Methods

| Method | Description |
| --- | --- |
| `Zipper(Containers&... cs)` | Constructs the zipper. It computes the `_size` (max bounds) and stores the `_begin` and `_end` iterator tuples. |
| `begin()` | Returns a `zipper_iterator` pointing to the first index where **all** provided components exist. |
| `end()` | Returns an iterator representing the end of the collection. |

---

#### 🔄 Data Flow Visualization

This diagram shows how the `life_system` uses the `Zipper` to filter the `Registry` data:

```mermaid
graph TD
    subgraph Registry_Data ["Registry Storage"]
        H[Health Array]
        R[Regen Array]
        D[Decay Array]
    end

    subgraph Zipper_Logic ["Zipper (H, R)"]
        Z[Matches Entities with BOTH Health + Regen]
    end

    subgraph System_Execution ["Life System"]
        Logic["Apply rate to points if clock >= 1s"]
    end

    H --> Zipper_Logic
    R --> Zipper_Logic
    Zipper_Logic -->|Filtered Tuple| System_Execution
    System_Execution -->|Write| H

```

> **Note on Performance:** The `Zipper` is designed to be highly efficient. By iterating over contiguous `hybrid_array` structures, it maintains high CPU cache hits, even when filtering out entities.
