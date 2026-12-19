#include <Windows.h> // WInMain を使うためのヘッダ
#include <d3d12.h>
#include <dxgi1_4.h>
#include <DirectXMath.h>
#include <wrl/client.h>
#include <cstring>
#include <d3dcompiler.h>
using Microsoft::WRL::ComPtr;


#pragma comment(lib, "d3d12.lib")
#pragma comment(lib, "dxgi.lib")
#pragma comment(lib, "dxguid.lib")
#pragma comment(lib, "d3dcompiler.lib")

struct Vertex
{
	DirectX::XMFLOAT3 position;  // 頂点座標 (x, y, z)
	DirectX::XMFLOAT4 color;     // 頂点色 (r, g, b, a)
};




LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam)
{
	switch (uMsg)
	{
	case WM_DESTROY:  // ×ボタンが押された時
		PostQuitMessage(0);  // 「アプリを終了します」とWindowsに通知
		return 0;
	//case WM_PAINT:    // ウィンドウの再描画が必要な時
	//	// 画面を更新する処理をここに書く
	//	return 0;
	//case WM_KEYDOWN:  // キーが押された時
	//	// キー入力の処理をここに書く
	//	return 0;
	}
	// 自分で処理しないメッセージはWindowsに任せる
	return DefWindowProc(hwnd, uMsg, wParam, lParam);
}

//LRESULT CALLBACK WindowProc(HWND hwnd, UINT uMsg, WPARAM wParam, LPARAM lParam);



void EnableDebugLayer()
{
#if defined(_DEBUG)
	// デバッグインターフェースを取得
	ComPtr<ID3D12Debug> debugController = nullptr;
	if (SUCCEEDED(D3D12GetDebugInterface(IID_PPV_ARGS(&debugController))))
	{
		// デバッグレイヤーを有効化
		debugController->EnableDebugLayer();

		// より詳細な検証を有効か (任意。動作は重くなる)
		ComPtr<ID3D12Debug1> debugController1 = nullptr;
		if (SUCCEEDED(debugController->QueryInterface(IID_PPV_ARGS(&debugController1))))
		{
			debugController1->SetEnableGPUBasedValidation(TRUE);
		}
	}
#endif
}

ComPtr<IDXGIFactory4> CreateFactory()
{
	ComPtr<IDXGIFactory4> factory = nullptr;
	UINT createFactoryFlags = 0;

#if defined(_DEBUG)
	// デバッグビルドではデバッグフラフを設定
	createFactoryFlags = DXGI_CREATE_FACTORY_DEBUG;
#endif

	HRESULT hr = CreateDXGIFactory2(createFactoryFlags, IID_PPV_ARGS(&factory));
	if (FAILED(hr))
	{
		// エラーハンドリング：ファクトリ－作戦失敗
		OutputDebugStringA("Failed to create DXGI factory\n");
		return nullptr;
	}

	return factory;
}

ComPtr<IDXGIAdapter1> GetHardwareAdapter(ComPtr<IDXGIFactory4> factory)
{
	ComPtr<IDXGIAdapter1> adapter = nullptr;

	// ハードウェアアダプターを順番に取得
	for (UINT adapterIndex = 0; ; ++adapterIndex)
	{
		adapter = nullptr;
		if (DXGI_ERROR_NOT_FOUND == factory->EnumAdapters1(adapterIndex, &adapter))
		{
			break; // アダプターが見つからない場合は終了
		}

		// アダプター情報を取得
		DXGI_ADAPTER_DESC1 desc;
		adapter->GetDesc1(&desc);

		// ソフトフェアアダプターをスキップ
		if (desc.Flags & DXGI_ADAPTER_FLAG_SOFTWARE)
		{
			continue;
		}

		// DirectX12対応テスト (最後の引数を nullptr にすると作成せず確認のみ行う)
		if (SUCCEEDED(D3D12CreateDevice(adapter.Get(), D3D_FEATURE_LEVEL_11_0, __uuidof(ID3D12Device), nullptr)))
		{
			return adapter; // 適切なアダプターを発見
		}

	}

	return nullptr;
}

ComPtr<ID3D12Device> CreateD3D12Device(ComPtr<IDXGIFactory4> factory, ComPtr<IDXGIAdapter1> adapter)
{
	ComPtr<ID3D12Device> device = nullptr;
	HRESULT hr = E_FAIL;

	// ハードウェアアダプターでデバイス作成を試行
	if (adapter != nullptr)
	{
		hr = D3D12CreateDevice(
			adapter.Get(),          // 使用するアダプター
			D3D_FEATURE_LEVEL_11_0, // 最小機能レベル
			IID_PPV_ARGS(&device)   // 作成されるデバイス
		);
	}
		
	if (FAILED(hr))
	{
		// フォールバック：WAPP(ソフトウェアアダプター)を試行
		ComPtr<IDXGIAdapter> warpAdapter = nullptr;
		hr = factory->EnumWarpAdapter(IID_PPV_ARGS(&warpAdapter));
		if (SUCCEEDED(hr))
		{
			hr = D3D12CreateDevice(warpAdapter.Get(), D3D_FEATURE_LEVEL_11_0, IID_PPV_ARGS(&device));
		}

		if (FAILED(hr))
		{
			OutputDebugStringA("Failed to create D3D12 Device\n");
			return nullptr;
		}

		OutputDebugStringA("Using WARP adapter\n");
	}

	return device;
}

ComPtr<ID3D12CommandQueue> CreateCommandQueue(ComPtr<ID3D12Device> device)
{
	// コマンドキューの設定
	D3D12_COMMAND_QUEUE_DESC queueDesc = {};
	queueDesc.Type = D3D12_COMMAND_LIST_TYPE_DIRECT;    // 直接実行型
	queueDesc.Priority = D3D12_COMMAND_QUEUE_PRIORITY_NORMAL;  // 通常優先度
	queueDesc.Flags = D3D12_COMMAND_QUEUE_FLAG_NONE;    // 特別フラグなし
	queueDesc.NodeMask = 0;                             // 単一GPU使用

	ComPtr<ID3D12CommandQueue> commandQueue = nullptr;
	HRESULT hr = device->CreateCommandQueue(&queueDesc, IID_PPV_ARGS(&commandQueue));

	if (FAILED(hr))
	{
		OutputDebugStringA("Failed to create Command Queue\n");
		return nullptr;
	}

	// デバッグ用の名前設定（任意だが推奨）
	commandQueue->SetName(L"Main Command Queue");    // SetName は常にワイド文字列を受け取るため L を付ける

	return commandQueue;
}

ComPtr<IDXGISwapChain3> CreateSwapChain(ComPtr<IDXGIFactory4> factory, ComPtr<ID3D12CommandQueue> commandQueue, HWND hwnd)
{
	// スワップチェーンの詳細設定
	DXGI_SWAP_CHAIN_DESC1 swapChainDesc = {};
	swapChainDesc.BufferCount = 2;                                // ダブルバッファリング
	swapChainDesc.Width = 1280;                                   // 画面幅
	swapChainDesc.Height = 720;                                   // 画面高
	swapChainDesc.Format = DXGI_FORMAT_R8G8B8A8_UNORM;            // ピクセルフォーマット
	swapChainDesc.BufferUsage = DXGI_USAGE_RENDER_TARGET_OUTPUT;  // レンダーターゲット用
	swapChainDesc.SwapEffect = DXGI_SWAP_EFFECT_FLIP_DISCARD;     // 高速切替
	swapChainDesc.SampleDesc.Count = 1;                           // マルチサンプリングなし

	ComPtr<IDXGISwapChain1> swapChain1 = nullptr;
	HRESULT hr = factory->CreateSwapChainForHwnd(
		commandQueue.Get(),      // コマンドキュー
		hwnd,              // ターゲットウィンドウ
		&swapChainDesc,    // 設定
		nullptr,           // フルスクリーン設定
		nullptr,           // 出力制限
		&swapChain1        // 作成されるスワップチェーン
	);

	if (FAILED(hr))
	{
		OutputDebugStringA("Failed to create Swap Chain\n");
		return nullptr;
	}

	// より高機能なインターフェースを取得
	ComPtr<IDXGISwapChain3> swapChain = nullptr;
	hr = swapChain1->QueryInterface(IID_PPV_ARGS(&swapChain));

	if (FAILED(hr))
	{
		OutputDebugStringA("Failed to cast to SwapChain3\n");
		return nullptr;
	}

	return swapChain;
}



int WINAPI WinMain(
	HINSTANCE hInstance,      // アプリケーションの識別番号
	HINSTANCE hPrevInstance,  // 基本使わなくていい
	LPSTR lpCmdLine,          // コマンドライン引数（起動時のオプション）
	int nCmdShow              // ウィンドウの表示方法（最大化、最小化など）

)
{
	// ウィンドウクラス登録
	WNDCLASS wc{  };
	wc.lpfnWndProc = WindowProc;           // ウィンドウプロシージャを指定
	wc.hInstance = hInstance;              // アプリケーションインスタンス
	wc.lpszClassName = "GameWindow";       // ウィンドウクラス名
	wc.hCursor = LoadCursor(NULL, IDC_ARROW);      // マウスカーソル
	wc.hbrBackground = (HBRUSH)(COLOR_WINDOW + 1); // 背景色

	RegisterClass(&wc);

	// ウィンドウ生成
	HWND hwnd = CreateWindow(
		"GameWindow",                // ウィンドウクラス名
		"My Game",                   // ウィンドウタイトル
		WS_OVERLAPPEDWINDOW,         // ウィンドウスタイル
		CW_USEDEFAULT, CW_USEDEFAULT,  // 位置（自動）
		800, 600,                    // サイズ（幅、高さ）
		NULL, NULL,                  // 親ウィンドウ、メニュー
		hInstance,                   // インスタンス
		NULL                         // 追加データ
	);

	ShowWindow(hwnd, nCmdShow);      // ウィンドウを表示

	// D3D12初期化
	EnableDebugLayer();															// 1. デバッグレイヤー
	ComPtr<IDXGIFactory4> factory = CreateFactory();                                   // 2. DXGI ファクトリー
	ComPtr<IDXGIAdapter1> adapter = GetHardwareAdapter(factory);                       // 3. アダプター
	ComPtr<ID3D12Device> device = CreateD3D12Device(factory, adapter);                 // 4. デバイス
	ComPtr<ID3D12CommandQueue> commandQueue = CreateCommandQueue(device);              // 5. コマンドキュー
	ComPtr<IDXGISwapChain3> swapChain = CreateSwapChain(factory, commandQueue, hwnd);  // 6. スワップチェーン




	// RTVディスクリプタヒープの作成例
	D3D12_DESCRIPTOR_HEAP_DESC rtvHeapDesc = {};
	rtvHeapDesc.NumDescriptors = 2; // スワップチェーンのバッファ数
	rtvHeapDesc.Type = D3D12_DESCRIPTOR_HEAP_TYPE_RTV;
	rtvHeapDesc.Flags = D3D12_DESCRIPTOR_HEAP_FLAG_NONE;   // RTV用はシェーダから参照しない

	ComPtr<ID3D12DescriptorHeap> rtvHeap;
	device->CreateDescriptorHeap(&rtvHeapDesc, IID_PPV_ARGS(&rtvHeap));

	// RTVハンドルの取得例
	D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
	UINT rtvDescriptorSize = device->GetDescriptorHandleIncrementSize(D3D12_DESCRIPTOR_HEAP_TYPE_RTV);
	
	// 2番目のRTVハンドルの計算
	rtvHandle.ptr += rtvDescriptorSize;

	// レンダーターゲット作成例
	ComPtr<ID3D12Resource> renderTargets[2];   // スワップチェーンでバッファが2つあるのでダブルバッファで

	for (int i = 0; i < 2; i++)
	{
		// スワップチェーンからバッファを取得
		swapChain->GetBuffer(i, IID_PPV_ARGS(&renderTargets[i]));

		// RTVハンドルの計算
		D3D12_CPU_DESCRIPTOR_HANDLE rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		rtvHandle.ptr += i * rtvDescriptorSize;

		// RTVの作成
		device->CreateRenderTargetView(renderTargets[i].Get(), nullptr, rtvHandle);
	}

	// コマンドアロケータ作成例
	ComPtr<ID3D12CommandAllocator> commandAllocators[2];

	for (int i = 0; i < 2; i++)
	{
		device->CreateCommandAllocator(
			D3D12_COMMAND_LIST_TYPE_DIRECT,
			IID_PPV_ARGS(&commandAllocators[i])
		);
	}

	// コマンドリスト作成例
	ComPtr<ID3D12GraphicsCommandList> commandList;
	device->CreateCommandList(
		0,
		D3D12_COMMAND_LIST_TYPE_DIRECT,
		commandAllocators[0].Get(),  // 作成時は先頭のアロケータを指定
		nullptr,
		IID_PPV_ARGS(&commandList)
	);

	// 初期状態でクローズしておく
	commandList->Close();

	
	Vertex triangleVertices[] =
	{
		// 上頂点 (赤色)
		{ { 0.0f, 0.5f, 0.0f }, { 1.0f, 0.0f, 0.0f, 1.0f} },
		// 右下頂点 (緑色)
		{ { 0.5f, -0.5f, 0.0f}, { 0.0f, 1.0f, 0.0f, 1.0f} },
		// 左下頂点 (青色)
		{ { -0.5f, -0.5f, 0.0f},{ 0.0f, 0.0f, 1.0f, 1.0f} }
	};

	// 1. 「CPUからデータを送り込めるメモリを使いたい」
	D3D12_HEAP_PROPERTIES heapProperty{};
	heapProperty.Type                 = D3D12_HEAP_TYPE_UPLOAD;
	heapProperty.CPUPageProperty      = D3D12_CPU_PAGE_PROPERTY_UNKNOWN;
	heapProperty.MemoryPoolPreference = D3D12_MEMORY_POOL_UNKNOWN;
	heapProperty.CreationNodeMask     = 1;
	heapProperty.VisibleNodeMask      = 1;

	// 2. 「頂点データ分のサイズの1次元バッファがほしい」
	D3D12_RESOURCE_DESC resourceDesc{};
	resourceDesc.Dimension			= D3D12_RESOURCE_DIMENSION_BUFFER;
	resourceDesc.Alignment			= 0;
	resourceDesc.Width				= sizeof(triangleVertices);
	resourceDesc.Height				= 1;
	resourceDesc.DepthOrArraySize   = 1;
	resourceDesc.MipLevels		    = 1;
	resourceDesc.Format             = DXGI_FORMAT_UNKNOWN;
	resourceDesc.SampleDesc.Count   = 1;
	resourceDesc.SampleDesc.Quality = 0;
	resourceDesc.Layout             = D3D12_TEXTURE_LAYOUT_ROW_MAJOR;
	resourceDesc.Flags              = D3D12_RESOURCE_FLAG_NONE;

	// 3. 「上記の条件でリソースを作成」
	ComPtr<ID3D12Resource> vertexBuffer;
	device->CreateCommittedResource(
		&heapProperty,                     // どこのメモリを使うか
		D3D12_HEAP_FLAG_NONE,              // ヒープフラグ
		&resourceDesc,                     // どんなリソースを作るか
		D3D12_RESOURCE_STATE_GENERIC_READ, // 初期状態
		nullptr,                           // クリア値
		IID_PPV_ARGS(&vertexBuffer)        // 作成されるリソース
	);

	// 頂点バッファにデータを転送する
	// CPU	からアクセス可能なアドレスを作成
	Vertex* data{};

	// バッファマップ (CPUから更新開始)
	// vertexBuffer を直接利用するのではなく、data を介して更新するイメージ
	vertexBuffer->Map(0, nullptr, reinterpret_cast<void**>(&data));

	// 頂点データをコピー 
	memcpy(data, triangleVertices, sizeof(triangleVertices));

	// コピーが終わっのでマップ解除 (CPUから更新終了)
	// ここまで来たら GPU から参照できるメモリ領域にコピー済みなので、triangleVertics は不要になる
	vertexBuffer->Unmap(0, nullptr);

	// 描画の際に利用するビュー
	D3D12_VERTEX_BUFFER_VIEW vertexBufferView;

	vertexBufferView.BufferLocation = vertexBuffer->GetGPUVirtualAddress(); // GPU から見たときのデータ格納アドレス (GPU 仮想アドレス)
	vertexBufferView.StrideInBytes = sizeof(Vertex);                        // 1頂点のサイズ
	vertexBufferView.SizeInBytes = sizeof(triangleVertices);                // 全体のサイズ

	// インデックスデータ (16bit符号なし整数)
	UINT16 triangleIndices[] = { 0, 1, 2 };

	UINT compileFlags = 0;
#if defined(_DEBUG)
	compileFlags = D3DCOMPILE_DEBUG | D3DCOMPILE_SKIP_OPTIMIZATION;
#endif

	ComPtr<ID3DBlob> vertexShader = nullptr;
	ComPtr<ID3DBlob> pixelShader  = nullptr;
	ComPtr<ID3DBlob> error		  = nullptr; // コンパイル成功時は nullptrのまま

	// 頂点シェーダのコンパイル
	HRESULT hr = D3DCompileFromFile(
		L"VertexShader.hlsl",     // ソースファイル
		nullptr,				  // マクロ定義 
		nullptr,				  // インクルードハンドラ
		"vs",					  // エントリーポイント
		"vs_5_0",                 // シェーダーモデル
		compileFlags,			  // コンパイルフラグ
		0,                        // エフェクトフラグ
		&vertexShader,            // コンパイル情報 
		&error					  // エラー情報
	);


	// ピクセルシェーダのコンパイル
	hr = D3DCompileFromFile(
		L"PixelShader.hlsl",nullptr, nullptr,
		"ps", "ps_5_0", compileFlags, 0,
		&pixelShader, &error
	);

	// 描画に必要なリソースをシェーダに伝える
	// 今回は特にリソースを利用しないので空で用意する
	D3D12_ROOT_SIGNATURE_DESC rootSignatureDesc{};


	// フェンスの生成例
	ComPtr<ID3D12Fence> fence;
	UINT64 fenceValue = 0;
	HANDLE fenceEvent;

	// フェンスの生成
	device->CreateFence(0, D3D12_FENCE_FLAG_NONE, IID_PPV_ARGS(&fence));
	// フェンスイベントの生成
	fenceEvent = CreateEvent(nullptr, FALSE, FALSE, nullptr);

	// GPU の処理完了を待つ関数
	auto waitForGpu = [&]()
		{
			// GPU の処理が終わったら fenceValue になるように設定する
			commandQueue->Signal(fence.Get(), ++fenceValue);

			// まだ終わっていなければ待つ
			if (fence->GetCompletedValue() < fenceValue)
			{
				// フェンス値が fenceValue に達したら fenceEvent をシグナル状態にする
				fence->SetEventOnCompletion(fenceValue, fenceEvent);
				// fenceEvent がシグナル状態になるまで CPU を止める
				WaitForSingleObject(fenceEvent, INFINITE);
			}
		};

		// メッセージループ
	MSG msg{};    // メッセージを格納する構造体
	while (msg.message != WM_QUIT) // メッセージが来るまで待機
	{
		if (PeekMessage(&msg, nullptr, 0, 0, PM_REMOVE))
		{

			TranslateMessage(&msg);          // キーボードメッセージを使いやすい形に変換
			DispatchMessage(&msg);           // 適切なウィンドウプロシージャに送信
			continue;
		}
	

		UINT currentBackBuffer = swapChain->GetCurrentBackBufferIndex();

		// ※ アロケータのリセット前に、このアロケータを使ったコマンドの
		//    GPU 実行完了をフェンスで待機しておくこと（後述）
		// コマンドアロケータとコマンドリストをリセット
		commandAllocators[currentBackBuffer]->Reset();
		commandList->Reset(commandAllocators[currentBackBuffer].Get(), nullptr);

		// レンダーターゲットを「絵を描く状態」に変更する (リソースバリア)
		D3D12_RESOURCE_BARRIER barrier = {};
		barrier.Type = D3D12_RESOURCE_BARRIER_TYPE_TRANSITION;
		barrier.Transition.pResource = renderTargets[currentBackBuffer].Get();
		barrier.Transition.Subresource = D3D12_RESOURCE_BARRIER_ALL_SUBRESOURCES;   // ← 追加
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_PRESENT;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_RENDER_TARGET;
		commandList->ResourceBarrier(1, &barrier);

		// レンダーターゲットの取得
		rtvHandle = rtvHeap->GetCPUDescriptorHandleForHeapStart();
		rtvHandle.ptr += currentBackBuffer * rtvDescriptorSize;

		// 画面クリア (青色)
		float clearColor[] = { 0.0f, 0.0f, 1.0f, 1.0f };
		commandList->ClearRenderTargetView(rtvHandle, clearColor, 0, nullptr);

		// レンダーターゲットを「絵を出す状態」に変更する (リソースバリア)
		barrier.Transition.StateBefore = D3D12_RESOURCE_STATE_RENDER_TARGET;
		barrier.Transition.StateAfter = D3D12_RESOURCE_STATE_PRESENT;
		commandList->ResourceBarrier(1, &barrier);

		// コマンドリストをクローズ
		commandList->Close();

		// 「画面をクリアする」コマンドリストを実行 → GPU が記録内容の実行を開始する
		ID3D12CommandList* lists[] = { commandList.Get() };
		commandQueue->ExecuteCommandLists(1, lists);
		swapChain->Present(1, 0);

		waitForGpu();
	}

	waitForGpu();
	CloseHandle(fenceEvent);

	return 0;
}
