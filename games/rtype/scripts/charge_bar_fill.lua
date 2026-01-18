-- Charge Bar Fill Script
-- Auto-destroys after a short time to allow the bar to be redrawn with new width

function on_update(entity_id, delta)
    -- Use per-entity elapsed time to track lifetime
    local success_time, time = pcall(function()
        local t = get_elapsed_time(entity_id)
        local _ = t.now
        return t
    end)

    if success_time then
        -- Destroy after 0.1 seconds (allows rendering, then cleanup)
        if time.now > 0.1 then
            kill(entity_id)
        end
    end
end

function input_manager(input, entity_id, delta)
    -- No input handling needed
end
