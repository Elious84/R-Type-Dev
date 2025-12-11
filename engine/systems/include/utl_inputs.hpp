// /*
// ** EPITECH PROJECT, 2025
// ** bootstrap
// ** File description:
// ** Inputs
// */

// #ifndef INPUTS_HPP_
// #define INPUTS_HPP_

// #include "Entity.hpp"
// #include "Registry.hpp"
// #include "sim_velocity.hpp"
// #include "utl_controllable.hpp"
// #include "sim_collision.hpp"
// #include "Zipper.hpp"
// #include <raylib.h>

// #define COMPONENT rtype::engine::component

// namespace rtype {
//     namespace engine {
//         namespace system {
//             /**
//              * @brief Updates entity velocities based on keyboard input (simple version)
//              *
//              * This system processes all entities that have both a `velocity`
//              * and a `controllable` component. For each matching entity:
//              *   - The velocity is reset to zero.
//              *   - The system reads the current keyboard state
//              *     and applies movement according to the `controllable::speed` value.
//              *
//              * Controls:
//              *   - Up arrow:    move up    (-y)
//              *   - Down arrow:  move down  (+y)
//              *   - Left arrow:  move left  (-x)
//              *   - Right arrow: move right (+x)
//              *
//              * @param delataTime Reference to the time between two ticks
//              * @param registry Reference to the ECS registry (kept for system signature consistency).
//              * @param vels Sparse array containing the velocity components of entities.
//              * @param ctrls Sparse array containing controllable components defining movement speed.
//              */
//             void control_system_simple(const float &deltaTime,
//                 rtype::engine::Registry &registry,
//                 containers::hybrid_array<COMPONENT::velocity> &vels,
//                 containers::hybrid_array<COMPONENT::controllable> &ctrls
//             );

//             /**
//              * @brief Updates entity velocities based on keyboard input with collision checking
//              *
//              * Same as control_system_simple but respects collision state to prevent
//              * movement in blocked directions. If the entity also has an associated 
//              * `collision` component, the system uses collision state information 
//              * (e.g., blocked directions) to modify or restrict movement.
//              *
//              * @param delataTime Reference to the time between two ticks
//              * @param registry Reference to the ECS registry
//              * @param vels Sparse array containing the velocity components
//              * @param ctrls Sparse array containing controllable components
//              * @param cols Sparse array containing collision components indicating
//              *             which directions or entities a given entity is colliding with.
//              */
//             void control_system(const float &deltaTime,
//                 rtype::engine::Registry &registry,
//                 containers::hybrid_array<COMPONENT::velocity> &vels,
//                 containers::hybrid_array<COMPONENT::controllable> &ctrls,
//                 containers::hybrid_array<COMPONENT::collision> &cols
//             );
//         }
//     }
// }

// #endif /* !INPUTS_HPP_ */
