#include "vmar_hybrid/hybrid.h"

#include <math.h>
#include <stdio.h>
#include <string.h>

static vmar_status constant_field(double time, const double *state, size_t n,
                                 double *derivative, void *context) {
    const double *velocity = (const double *)context;
    size_t i;
    (void)time;
    (void)state;
    for (i = 0; i < n; ++i) derivative[i] = velocity[i];
    return VMAR_OK;
}

static vmar_status failed_field(double time, const double *state, size_t n,
                               double *derivative, void *context) {
    (void)time; (void)state; (void)n; (void)derivative; (void)context;
    return VMAR_ERR_FIELD;
}

static vmar_hybrid_status threshold_guard(double time, const double *state, size_t n,
                                           double *value, void *context) {
    (void)time; (void)n;
    *value = state[0] - *(const double *)context;
    return VMAR_HYBRID_OK;
}

static vmar_hybrid_status failed_guard(double time, const double *state, size_t n,
                                       double *value, void *context) {
    (void)time; (void)state; (void)n; (void)value; (void)context;
    return VMAR_HYBRID_ERR_GUARD;
}

static vmar_hybrid_status reset_to_value(double time, const double *pre, size_t n,
                                          double *post, void *context) {
    size_t i;
    (void)time; (void)pre;
    for (i = 0; i < n; ++i) post[i] = *(const double *)context;
    return VMAR_HYBRID_OK;
}

static vmar_hybrid_status failed_reset(double time, const double *pre, size_t n,
                                       double *post, void *context) {
    (void)time; (void)pre; (void)n; (void)post; (void)context;
    return VMAR_HYBRID_ERR_RESET;
}

static int require(int condition, const char *case_name) {
    if (!condition) fprintf(stderr, "FAIL: %s\n", case_name);
    return condition;
}

static int run_transition(vmar_integrator method, vmar_hybrid_direction direction,
                          double initial, double velocity, double threshold,
                          double expected_time, size_t expected_mode) {
    double reset_value = 0.0;
    vmar_hybrid_mode modes[2] = {
        {constant_field, &velocity}, {constant_field, &velocity}
    };
    vmar_hybrid_event event = {
        0U, 1U, 0, direction, threshold_guard, &threshold, reset_to_value, &reset_value
    };
    vmar_hybrid_model model = {1U, 2U, modes, 1U, &event};
    double state[1] = {initial}, next[1] = {-99.0}, workspace[8];
    vmar_hybrid_result result = {-99.0, SIZE_MAX, SIZE_MAX};
    vmar_hybrid_status status = vmar_hybrid_advance(method, 0.0, 2.0, &model, 0U,
        state, 1U, 1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
    return require(status == VMAR_HYBRID_OK && result.event_index == 0U &&
        result.active_mode == expected_mode && fabs(result.advanced_time - expected_time) < 1e-8 &&
        fabs(next[0]) < 1e-14, "transition localization/reset/mode");
}

int main(void) {
    int ok = 1;
    double up = 1.0, down = -1.0, threshold = 1.0;
    vmar_hybrid_mode modes[3] = {
        {constant_field, &up}, {constant_field, &down}, {constant_field, &up}
    };
    double state[1], next[1], workspace[8];
    vmar_hybrid_result result;
    vmar_hybrid_status status;

    ok &= require(vmar_hybrid_workspace_required(2U) == 16U &&
                  vmar_hybrid_workspace_required(0U) == 0U, "workspace query");

    /* Rising crossing with RK4, the original H01 base case. */
    ok &= run_transition(VMAR_RK4, VMAR_HYBRID_RISING, 0.0, 1.0, 1.0, 1.0, 1U);

    /* A falling guard and a bidirectional guard both cross at t=1. */
    {
        double reset_value = 0.0, lower_threshold = -1.0;
        vmar_hybrid_mode local_modes[2] = {
            {constant_field, &up}, {constant_field, &down}
        };
        vmar_hybrid_event falling = {
            1U, 0U, 0, VMAR_HYBRID_FALLING, threshold_guard,
            &lower_threshold, reset_to_value, &reset_value
        };
        vmar_hybrid_event either = {
            1U, 0U, 0, VMAR_HYBRID_EITHER, threshold_guard,
            &lower_threshold, reset_to_value, &reset_value
        };
        vmar_hybrid_model model = {1U, 2U, local_modes, 1U, &falling};
        state[0] = 0.0; next[0] = -9.0;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 1U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_OK && result.active_mode == 0U &&
            fabs(result.advanced_time - 1.0) < 1e-8 && fabs(next[0]) < 1e-14,
            "falling guard");
        model.events = &either;
        state[0] = 0.0;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 1U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_OK && result.active_mode == 0U &&
            fabs(result.advanced_time - 1.0) < 1e-8, "either-direction guard");
    }

    /* Euler integration and deterministic tie-breaking by lower priority. */
    {
        double reset_value = 0.0;
        vmar_hybrid_event events[2] = {
            {0U, 1U, 5, VMAR_HYBRID_RISING, threshold_guard, &threshold, reset_to_value, &reset_value},
            {0U, 2U, -1, VMAR_HYBRID_RISING, threshold_guard, &threshold, reset_to_value, &reset_value}
        };
        vmar_hybrid_model model = {1U, 3U, modes, 2U, events};
        state[0] = 0.0; next[0] = -9.0;
        status = vmar_hybrid_advance(VMAR_EULER, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_OK && result.event_index == 1U &&
            result.active_mode == 2U && fabs(result.advanced_time - 1.0) < 1e-8,
            "Euler and event priority tie");
    }


    /* Multi-state no-event propagation uses independent state coordinates. */
    {
        double velocity2[2] = {1.0, -2.0};
        vmar_hybrid_mode mode2 = {constant_field, velocity2};
        vmar_hybrid_model model = {2U, 1U, &mode2, 0U, NULL};
        double state2[2] = {0.0, 3.0}, next2[2] = {-9.0, -9.0}, workspace2[16];
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 0.5, &model, 0U, state2, 2U,
            1e-12, 1e-10, 64U, workspace2, 16U, next2, 2U, &result);
        ok &= require(status == VMAR_HYBRID_OK && result.event_index == VMAR_HYBRID_NO_EVENT &&
            fabs(next2[0] - 0.5) < 1e-14 && fabs(next2[1] - 2.0) < 1e-14,
            "two-dimensional state propagation");
    }

    /* No crossing: advance to the proposed endpoint without changing mode. */
    {
        double reset_value = 0.0;
        vmar_hybrid_event event = {
            0U, 1U, 0, VMAR_HYBRID_RISING, threshold_guard, &threshold, reset_to_value, &reset_value
        };
        vmar_hybrid_model model = {1U, 2U, modes, 1U, &event};
        state[0] = 0.0; next[0] = -9.0;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 0.25, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_OK && result.event_index == VMAR_HYBRID_NO_EVENT &&
            result.active_mode == 0U && fabs(result.advanced_time - 0.25) < 1e-14 &&
            fabs(next[0] - 0.25) < 1e-14, "no-event step");
    }

    /* Error paths leave caller output and result buffers untouched. */
    {
        double reset_value = 0.0, non_mid_threshold = 0.73;
        vmar_hybrid_event event = {
            0U, 1U, 0, VMAR_HYBRID_RISING, threshold_guard, &threshold, reset_to_value, &reset_value
        };
        vmar_hybrid_mode failing_modes[2] = {
            {failed_field, NULL}, {constant_field, &down}
        };
        vmar_hybrid_model model = {1U, 2U, modes, 1U, &event};
        state[0] = 0.0; next[0] = -77.0;
        result.advanced_time = -77.0; result.active_mode = 77U; result.event_index = 77U;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 7U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_ERR_WORKSPACE && next[0] == -77.0 &&
            result.advanced_time == -77.0 && result.active_mode == 77U && result.event_index == 77U,
            "workspace error atomicity");

        event.guard = failed_guard;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_ERR_GUARD && next[0] == -77.0 &&
            result.advanced_time == -77.0, "guard error atomicity");

        event.guard = threshold_guard;
        event.reset = failed_reset;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_ERR_RESET && next[0] == -77.0 &&
            result.advanced_time == -77.0, "reset error atomicity");


        event.guard = threshold_guard;
        event.guard_context = &non_mid_threshold;
        event.reset = reset_to_value;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 1U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_ERR_LOCALIZATION && next[0] == -77.0 &&
            result.advanced_time == -77.0, "localization limit atomicity");

        model.modes = failing_modes;
        event.guard_context = &threshold;
        event.reset = reset_to_value;
        status = vmar_hybrid_advance(VMAR_RK4, 0.0, 2.0, &model, 0U, state, 1U,
            1e-12, 1e-10, 64U, workspace, 8U, next, 1U, &result);
        ok &= require(status == VMAR_HYBRID_ERR_FIELD && next[0] == -77.0 &&
            result.advanced_time == -77.0, "field error atomicity");
    }

    if (!ok) return 1;
    puts("hybrid event contracts PASS (modes, guards, priority, Euler/RK4, no-event, dimensions, errors)");
    return 0;
}
