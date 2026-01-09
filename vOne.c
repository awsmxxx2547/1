#include <stdio.h>
#include <stdlib.h>
#include <stdint.h>
#include <stdbool.h>

#include <vulkan/vulkan.h>
#include <vulkan/vulkan_core.h>

#define GLFW_INCLUDE_VULKAN
#include <GLFW/glfw3.h>

#ifdef NDEBUG
    const bool _enable_validation_layers = false;
#else
    const bool _enable_validation_layers = true;
#endif

typedef struct {
    const char** exts;
    const char** layers;
    uint32_t n_exts;
    uint32_t n_layers;

    VkInstance instance;
    VkSurfaceKHR surface;
    GLFWwindow* window;

    VkPhysicalDevice physical_device;
    VkDevice logical_device;

    VkQueue graphics_queue;
    VkQueue present_queue;
    int32_t graphics_queue_family_index;
    int32_t present_queue_family_index;
} VContext;

static bool _set_extensions(VContext* ctx) {
    ctx->exts = glfwGetRequiredInstanceExtensions(&ctx->n_exts);
    if (!ctx->exts || ctx->n_exts == 0) {
        fprintf(stderr, "vOne: failed to get required extensions.\n");
        return false;
    }

    fprintf(stdout, "vOne: set %u extensions.\n", ctx->n_exts);
    return true;
}

static bool _set_validation_layers(VContext* ctx) {



    fprintf(stdout, "vOne: set %u validation layers.\n", ctx->n_layers);
    return true;
}

static bool _create_instance(VContext ctx) {
    VkApplicationInfo app_info = {
        .sType = VK_STRUCTURE_TYPE_APPLICATION_INFO,
        .pApplicationName = "vOne",
        .applicationVersion = VK_MAKE_VERSION(0, 1, 1),
        .pEngineName = "NONE",
        .engineVersion = VK_MAKE_VERSION(0, 1, 1),
        .apiVersion = VK_API_VERSION_1_4
    };

    VkInstanceCreateInfo create_info = {
        .sType = VK_STRUCTURE_TYPE_INSTANCE_CREATE_INFO,
        .pApplicationInfo = &app_info,
        .ppEnabledExtensionNames = ctx.exts,
        .ppEnabledLayerNames = ctx.layers,
        .enabledExtensionCount = ctx.n_exts,
        .enabledLayerCount = ctx.n_layers,
        // .flags =
    };
    return true;
}

int main(void) {

    VContext ctx;

    if (!glfwInit()) return -1;

    glfwWindowHint(GLFW_CLIENT_API, GLFW_NO_API);

    // ---

    if (!_set_extensions(&ctx)) goto cleanup;

    if (!_set_validation_layers(&ctx)) goto cleanup;

cleanup:

    goto exit;
exit:
    exit(1);

    return 0;
}
