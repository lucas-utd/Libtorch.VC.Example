# Libtorch.VC.Example

A minimal Visual Studio C++ example that demonstrates building and running an executable which links against LibTorch (the PyTorch C++ API) on Windows.

This repository intentionally uses native MSBuild/Visual Studio project files rather than CMake to show how to configure include paths, library paths, and link settings directly inside Visual Studio. Using a VS project can be simpler in certain scenarios:

- Easier integration with other Visual Studio projects (for example, mixed solutions that contain C#/.NET projects).
- Simpler to debug, profile, and inspect build settings from within the Visual Studio IDE.

If you prefer CMake, you can adapt these settings to a CMakeLists.txt; this example focuses on the VS/MSBuild workflow to speed up getting started on Windows.


## Repository layout

- `Libtorch.VC.Example/` — Visual Studio project and source (main.cpp).
- `Directory.Build.props` — shared MSBuild properties controlling LibTorch and CUDA paths and library lists. This file is included at the solution level.

## Prerequisites

- Windows 10/11
- Visual Studio 2022 (MSVC v143) with "Desktop development with C++" workload installed
- (Optional) Developer PowerShell or Developer Command Prompt for MSBuild usage
 - [libtorch-win-shared-with-deps-2.5.1+cu124](https://download.pytorch.org/libtorch/cu124/libtorch-win-shared-with-deps-2.5.1%2Bcu124.zip)
 - [libtorch-win-shared-with-deps-debug-2.5.1+cu124](https://download.pytorch.org/libtorch/cu124/libtorch-win-shared-with-deps-debug-2.5.1%2Bcu124.zip)
 - [cuda12.4](https://developer.download.nvidia.com/compute/cuda/12.4.0/network_installers/cuda_12.4.0_windows_network.exe)
   

## Configure LibTorch and CUDA paths

`Directory.Build.props` contains properties you should update to point to your local LibTorch and CUDA installations:

- `LibTorchDebugRoot` and `LibTorchReleaseRoot` — full path to the LibTorch root folders for Debug and Release packages
- `CUDAToolkitRoot` — path to your CUDA install (e.g., `C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.4`)

Example (already present in the file):

```xml
<LibTorchDebugRoot>D:\Path\to\libtorch-win-shared-with-deps-debug-<version>\libtorch</LibTorchDebugRoot>
<LibTorchReleaseRoot>D:\Path\to\libtorch-win-shared-with-deps-<version>\libtorch</LibTorchReleaseRoot>
<CUDAToolkitRoot>C:\Program Files\NVIDIA GPU Computing Toolkit\CUDA\v12.4</CUDAToolkitRoot>
```

Please adjust these paths to match your local setup.

## Build (Visual Studio)

1. Open `Libtorch.VC.Example.sln` in Visual Studio (double-click the `.sln` file).
2. Select `Debug|x64` or `Release|x64` as the solution configuration.
3. Build the solution (Build → Build Solution).

The project contains an MSBuild target that copies LibTorch DLLs from the configured `$(LibTorchLib)` directory into the build output directory so the executable can find the DLLs at runtime.

## Build (command line)

Open Developer PowerShell for VS and run:

```powershell
msbuild "D:\Path\to\Libtorch.VC.Example.sln" /t:Build /p:Configuration=Debug /p:Platform=x64
```

## Run

After a successful build, run the generated executable from the output folder (e.g., `x64\Debug\Libtorch.VC.Example.exe`). The copy step should have placed required `.dll` files (like `c10.dll`) alongside the executable.

If the app complains about missing DLLs:
- Verify `Directory.Build.props`'s `LibTorchRoot`/`LibTorchLib` path points to the correct folder with LibTorch `.dll` files.
- If your DLLs live in a `bin` subfolder, update the `CopyLibTorchDlls` target in the `.vcxproj` or change `LibTorchLib` accordingly.

## Suppressing warnings from LibTorch headers

The project marks the LibTorch include directories as external using MSVC's `/external:I` and sets `/external:W0` to suppress warnings originating from those headers. This reduces noise from third-party code.

It also sets `<ExternalWarningLevel>TurnOffAllWarnings</ExternalWarningLevel>` in the project files to ensure no warnings are emitted from external headers.
Additionally, it configures the project to suppress 4267 (conversion from 'size_t' to 'type', possible loss of data) warnings, which are common in LibTorch headers.

## Explanation of the changes made to include LibTorch

This project was updated so the Visual Studio build system can find LibTorch headers, link to the correct libraries, and copy runtime DLLs into the output folder. The main edits are summarized below.

1. Directory.Build.props

- `LibTorchInclude` — path to the main LibTorch include directory. Used by the project's `AdditionalIncludeDirectories` so the compiler can find LibTorch headers.
- `LibTorchIncludeApi` — path to the LibTorch C++ API include directory. Also added to `AdditionalIncludeDirectories` for headers exposed by the torch C++ API.
- `LibTorchLib` — path to the LibTorch `lib` folder. Used by the project's `AdditionalLibraryDirectories` so the linker can find the `.lib` files.
- `LibTorchLibs` — a semicolon-separated list of required LibTorch `.lib` files (for example `c10.lib`, `torch.lib`, `torch_cuda.lib`, etc.). Injected into the linker's `AdditionalDependencies`.
- `LibTorchAdditionalParams` — extra linker arguments required for correct behavior in some configurations. For example, adding `-INCLUDE:?warp_size@cuda@at@@YAHXZ` forces the linker to pull in a CUDA-related symbol from `torch_cuda.lib`, which can be necessary to ensure CUDA static initialization occurs. See this discussion for background: https://github.com/pytorch/pytorch/issues/33435#issuecomment-685241862

2. Libtorch.VC.Example.vcxproj

- The project's `<Link>` settings were updated to include `$(LibTorchLibs)` and `$(LibTorchAdditionalParams)` in `AdditionalDependencies` so the final binary links against the required LibTorch components.
- The build file also contains a post-build target that copies LibTorch runtime DLLs (for example `c10.dll`) from `$(LibTorchLib)` to `$(OutDir)`, ensuring those DLLs are available next to the executable at runtime.

Together these edits let you build and run the example with the correct include/library paths, link-time dependencies, and runtime DLLs in place.
