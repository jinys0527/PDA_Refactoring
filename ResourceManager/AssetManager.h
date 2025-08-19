#pragma once

#include <unordered_map>
#include <filesystem>
#include <wrl/client.h>
#include "D2DRenderer.h"
#include "AnimationClip.h"
#include <iostream>
#include <cstring>

class AssetManager
{
public:
	using AnimationClips = std::vector<std::pair<std::string, AnimationClip>>;
	AssetManager(D2DRenderer& renderer) : m_Renderer(renderer)
	{
	}
	~AssetManager() = default;

	void Init(const std::filesystem::path& rootPath);

	Microsoft::WRL::ComPtr<ID2D1Bitmap1> LoadTexture(std::wstring keyWide, std::filesystem::path fullPath);
	const AnimationClips& LoadAnimation(std::wstring keyWide, std::filesystem::path fullPath);

	Microsoft::WRL::ComPtr<ID2D1Bitmap1> GetTexture(const std::wstring& key) const;
	const AnimationClips& GetClips(const std::wstring& key) const;

private:
	std::unordered_map<std::wstring, Microsoft::WRL::ComPtr<ID2D1Bitmap1>> m_Textures;
	std::unordered_map<std::wstring, AnimationClips> m_Animations;
	D2DRenderer& m_Renderer;
};