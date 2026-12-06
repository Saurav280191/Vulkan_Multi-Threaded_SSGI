#pragma once
#include <vector>
#include <vulkan/vulkan.h>
#include "Window.h"

class VulkanContext
{
public:
	VulkanContext() = default;
	~VulkanContext();
	VulkanContext(const VulkanContext&) = delete;
	VulkanContext& operator=(const VulkanContext&) = delete;

	bool Init(Window& _window);
	void WaitIdle();
	
	bool CreateBuffer(VkDeviceSize _size, 
		VkBufferUsageFlags _usage,
		VkMemoryPropertyFlags _properties, 
		VkBuffer& _buffer, 
		VkDeviceMemory& _bufferMemory);

#pragma region Getters
	VkDevice GetDevice() const { return mDevice; }
	VkQueue GetGraphicsQueue() const { return mGraphicsQueue; }
	VkQueue GetPresentQueue() const { return mPresentQueue; }
	VkSurfaceKHR GetSurface() const { return mSurface; }
	VkSwapchainKHR GetSwapchain() const { return mSwapChain; }
	VkRenderPass GetRenderPass() const { return mRenderPass; }
	VkPhysicalDevice GetPhysicalDevice() const { return mPhysicalDevice; }
	VkExtent2D GetSwapchainExtent() const { return mSwapchainExtent; }
	VkFormat GetSwapchainFormat() const { return mSwapchainFormat; }
	const std::vector<VkImage>& GetSwapchainImages() const { return mSwapchainImages; }
	const std::vector<VkImageView>& GetSwapchainImageViews() const { return mSwapchainImageViews; }
	uint32_t GetGraphicsQueueFamily() const { return mGraphicsQueueFamily; }
	uint32_t GetPresentQueueFamily() const { return mPresentQueueFamily; }
#pragma endregion

private:
	bool SetupDebugMessenger();

	// Opens the app's connection to vulkan
	bool CreateInstance();
	bool CreateSurface(Window& _window);
	bool PickPhysicalDevice();
	bool CreateDevice();
	bool CreateSwapchain();
	bool CreateRenderPass();
	
	uint32_t FindMemoryType(uint32_t _typeFilter, VkMemoryPropertyFlags _properties);
	
#pragma region Validation Layer Functions and Variables
	
	bool CheckValidationLayerSupport() const;
	
	static void PopulateDebugMessengerCreateInfo(VkDebugUtilsMessengerCreateInfoEXT& _createInfo);
	
	static VKAPI_ATTR VkBool32 VKAPI_CALL DebugCallback(
		VkDebugUtilsMessageSeverityFlagBitsEXT _severity,
		VkDebugUtilsMessageTypeFlagsEXT _type,
		const VkDebugUtilsMessengerCallbackDataEXT* _pCallbackData,
		void* _pUserData);

#ifdef NDEBUG
	static constexpr bool kEnableValidation = false;
#else
	static constexpr bool kEnableValidation = true;
#endif
	static constexpr const char* kValidationLayerName = "VK_LAYER_KHRONOS_validation";

	bool mValidationEnabled = false;
	VkDebugUtilsMessengerEXT mDebugMessenger = VK_NULL_HANDLE;

#pragma endregion

	VkInstance mInstance = VK_NULL_HANDLE;
	VkPhysicalDevice mPhysicalDevice = VK_NULL_HANDLE;
	VkDevice mDevice = VK_NULL_HANDLE;
	VkQueue mGraphicsQueue = VK_NULL_HANDLE;
	VkQueue mPresentQueue = VK_NULL_HANDLE;
	VkSurfaceKHR mSurface = VK_NULL_HANDLE;
	VkSwapchainKHR mSwapChain = VK_NULL_HANDLE;
	VkRenderPass mRenderPass = VK_NULL_HANDLE;
	VkExtent2D mSwapchainExtent{};
	VkFormat mSwapchainFormat = VK_FORMAT_UNDEFINED;
	std::vector<VkImage> mSwapchainImages;
	std::vector<VkImageView> mSwapchainImageViews;
	uint32_t mGraphicsQueueFamily = 0;
	uint32_t mPresentQueueFamily = 0;
};

