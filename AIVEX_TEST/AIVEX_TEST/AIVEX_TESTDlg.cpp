
// AIVEX_TESTDlg.cpp: 구현 파일
//

#include "pch.h"
#include "framework.h"
#include "AIVEX_TEST.h"
#include "AIVEX_TESTDlg.h"
#include "afxdialogex.h"
#include "Logger.h"
#include "Data.h"
#include "cimgImageObject.h"
#include "cimgBlur.h"
#include "Blur.h"

#include <filesystem>

#ifdef _DEBUG
#define new DEBUG_NEW
#endif


// 응용 프로그램 정보에 사용되는 CAboutDlg 대화 상자입니다.

class CAboutDlg : public CDialogEx
{
public:
	CAboutDlg();

// 대화 상자 데이터입니다.
#ifdef AFX_DESIGN_TIME
	enum { IDD = IDD_ABOUTBOX };
#endif

	protected:
	virtual void DoDataExchange(CDataExchange* pDX);    // DDX/DDV 지원입니다.

// 구현입니다.
protected:
	DECLARE_MESSAGE_MAP()
};

CAboutDlg::CAboutDlg() : CDialogEx(IDD_ABOUTBOX)
{
}

void CAboutDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
}

BEGIN_MESSAGE_MAP(CAboutDlg, CDialogEx)
END_MESSAGE_MAP()


// CAIVEXTESTDlg 대화 상자



CAIVEXTESTDlg::CAIVEXTESTDlg(CWnd* pParent /*=nullptr*/)
	: CDialogEx(IDD_AIVEX_TEST_DIALOG, pParent)
{
	m_hIcon = AfxGetApp()->LoadIcon(IDR_MAINFRAME);
}

void CAIVEXTESTDlg::DoDataExchange(CDataExchange* pDX)
{
	CDialogEx::DoDataExchange(pDX);
	DDX_Control(pDX, IDC_TEXT_IMAGEPATH, m_textImagepath);
	DDX_Control(pDX, IDC_TEXT_RESULTPATH, m_textResultPath);
	DDX_Control(pDX, IDC_STATIC_TEXT_KERNELSIZE, m_textKernelSize);
}

BEGIN_MESSAGE_MAP(CAIVEXTESTDlg, CDialogEx)
	ON_WM_SYSCOMMAND()
	ON_WM_PAINT()
	ON_WM_QUERYDRAGICON()
	ON_BN_CLICKED(IDC_BUTTON_BLUR, &CAIVEXTESTDlg::OnBnClickedButtonBlur)
	ON_BN_CLICKED(IDC_BUTTON_SAVE, &CAIVEXTESTDlg::OnBnClickedButtonSave)
END_MESSAGE_MAP()


// CAIVEXTESTDlg 메시지 처리기

BOOL CAIVEXTESTDlg::OnInitDialog()
{
	CDialogEx::OnInitDialog();

	// 시스템 메뉴에 "정보..." 메뉴 항목을 추가합니다.

	// IDM_ABOUTBOX는 시스템 명령 범위에 있어야 합니다.
	ASSERT((IDM_ABOUTBOX & 0xFFF0) == IDM_ABOUTBOX);
	ASSERT(IDM_ABOUTBOX < 0xF000);

	CMenu* pSysMenu = GetSystemMenu(FALSE);
	if (pSysMenu != nullptr)
	{
		BOOL bNameValid;
		CString strAboutMenu;
		bNameValid = strAboutMenu.LoadString(IDS_ABOUTBOX);
		ASSERT(bNameValid);
		if (!strAboutMenu.IsEmpty())
		{
			pSysMenu->AppendMenu(MF_SEPARATOR);
			pSysMenu->AppendMenu(MF_STRING, IDM_ABOUTBOX, strAboutMenu);
		}
	}

	// 이 대화 상자의 아이콘을 설정합니다.  응용 프로그램의 주 창이 대화 상자가 아닐 경우에는
	//  프레임워크가 이 작업을 자동으로 수행합니다.
	SetIcon(m_hIcon, TRUE);			// 큰 아이콘을 설정합니다.
	SetIcon(m_hIcon, FALSE);		// 작은 아이콘을 설정합니다.

	// TODO: 여기에 추가 초기화 작업을 추가합니다.



	return TRUE;  // 포커스를 컨트롤에 설정하지 않으면 TRUE를 반환합니다.
}

void CAIVEXTESTDlg::OnSysCommand(UINT nID, LPARAM lParam)
{
	if ((nID & 0xFFF0) == IDM_ABOUTBOX)
	{
		CAboutDlg dlgAbout;
		dlgAbout.DoModal();
	}
	else
	{
		CDialogEx::OnSysCommand(nID, lParam);
	}
}

// 대화 상자에 최소화 단추를 추가할 경우 아이콘을 그리려면
//  아래 코드가 필요합니다.  문서/뷰 모델을 사용하는 MFC 애플리케이션의 경우에는
//  프레임워크에서 이 작업을 자동으로 수행합니다.

void CAIVEXTESTDlg::OnPaint()
{
	if (IsIconic())
	{
		CPaintDC dc(this); // 그리기를 위한 디바이스 컨텍스트입니다.

		SendMessage(WM_ICONERASEBKGND, reinterpret_cast<WPARAM>(dc.GetSafeHdc()), 0);

		// 클라이언트 사각형에서 아이콘을 가운데에 맞춥니다.
		int cxIcon = GetSystemMetrics(SM_CXICON);
		int cyIcon = GetSystemMetrics(SM_CYICON);
		CRect rect;
		GetClientRect(&rect);
		int x = (rect.Width() - cxIcon + 1) / 2;
		int y = (rect.Height() - cyIcon + 1) / 2;

		// 아이콘을 그립니다.
		dc.DrawIcon(x, y, m_hIcon);
	}
	else
	{
		CDialogEx::OnPaint();
	}
}

// 사용자가 최소화된 창을 끄는 동안에 커서가 표시되도록 시스템에서
//  이 함수를 호출합니다.
HCURSOR CAIVEXTESTDlg::OnQueryDragIcon()
{
	return static_cast<HCURSOR>(m_hIcon);
}


void CAIVEXTESTDlg::OnBnClickedButtonBlur()
{
	Logger::Instance().Log("Image blur start");

	OptionData option;
	Data data;
	std::string optionPath = data.GetExeDir() + "\\option.txt";

	if (GetFileAttributesA(optionPath.c_str()) == INVALID_FILE_ATTRIBUTES)
	{
		data.CreateDefaultOptionFile(optionPath);
		Logger::Instance().Log("Option file not found. Creating default.");
	}

	if (!data.LoadOptionFile(optionPath, option))
	{
		Logger::Instance().Log("Option file load err.");
		return;
	}

	m_textImagepath.SetWindowTextA(option.imagePath.c_str());
	m_textResultPath.SetWindowTextA(option.outputPath.c_str());
	CString kelnelsize;
	kelnelsize.Format("%d", option.kernelSize);
	m_textKernelSize.SetWindowTextA(kelnelsize);

	std::vector<std::string> files;
	if (!GetImageFilesInFolder(option.imagePath, files))
	{
		Logger::Instance().Log("image files not exist.");
		return;
	}

	std::filesystem::path outputPath = option.outputPath;
	std::filesystem::create_directories(outputPath);

	const size_t maxThreads = 3;
	std::vector<std::thread> workers;

	auto start = std::chrono::high_resolution_clock::now();

	for (const auto& file : files)
	{
		workers.emplace_back([&, file]()
			{
				cv::Mat src = cv::imread(file, cv::IMREAD_UNCHANGED);
				Logger::Instance().Log("Processing image: " + file);
				if (src.empty())
				{
					Logger::Instance().Log("Failed to read image: " + file);
					return;
				}
				if (src.channels() != 1)
				{
					Logger::Instance().Log("Skipping image (not grayscale): " + file);
					return;
				}

				cimgImageObject srcObj;
				srcObj.Create(src.cols, src.rows, src.channels());
				std::memcpy(
					srcObj.Data(),
					src.data,
					src.cols * src.rows * src.channels()
				);

				cimgImageObject dstObj;

				if (!cimgBlur::cImageBlur(&srcObj, &dstObj, option.kernelSize))
				{
					Logger::Instance().Log("CImg Blur failed for image: " + file);
					return;
				}

				cv::Mat dst(
					src.rows,
					src.cols,
					src.type(),
					dstObj.Data()
				);

				std::string dstFilename =
					(outputPath / ("cimgblur_" +
						std::filesystem::path(file).filename().string())).string();

				cv::imwrite(dstFilename, dst.clone());
			});

		if (workers.size() >= maxThreads)
		{
			for (auto& t : workers)
				t.join();
			workers.clear();
		}
	}

	for (auto& t : workers)
		t.join();

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	Logger::Instance().Log("blur images saved");

	std::string durationStr = std::to_string(duration.count());
	Logger::Instance().Log("CImg Blur processing time : " + durationStr + "ms");
}


void CAIVEXTESTDlg::OnBnClickedButtonSave()
{

	Logger::Instance().Log("Image blur start");

	OptionData option;
	Data data;
	std::string optionPath = data.GetExeDir() + "\\option.txt";

	if (GetFileAttributesA(optionPath.c_str()) == INVALID_FILE_ATTRIBUTES)
	{
		data.CreateDefaultOptionFile(optionPath);
		Logger::Instance().Log("Option file not found. Creating default.");
	}

	if (!data.LoadOptionFile(optionPath, option))
	{
		Logger::Instance().Log("Option file load err.");
		return;
	}

	m_textImagepath.SetWindowTextA(option.imagePath.c_str());
	m_textResultPath.SetWindowTextA(option.outputPath.c_str());
	CString kelnelsize;
	kelnelsize.Format("%d", option.kernelSize);
	m_textKernelSize.SetWindowTextA(kelnelsize);

	std::vector<std::string> files;
	if (!GetImageFilesInFolder(option.imagePath, files))
	{
		Logger::Instance().Log("image files not exist.");
		return;
	}

	std::filesystem::path outputPath = option.outputPath;
	std::filesystem::create_directories(outputPath);

	const size_t maxThreads = 3;
	std::vector<std::thread> workers;

	auto start = std::chrono::high_resolution_clock::now();

	for (const auto& file : files)
	{
		workers.emplace_back([&, file]()
			{
				cv::Mat src = cv::imread(file, cv::IMREAD_UNCHANGED);
				Logger::Instance().Log("Processing image: " + file);
				if (src.empty())
				{
					Logger::Instance().Log("Failed to read image: " + file);
					return;
				}

				if (src.channels() != 1)
				{
					Logger::Instance().Log("Skipping image (not grayscale): " + file);
					return;
				}

				ImageObject srcObj = src;
				ImageObject dstObj;

				if (!cvBlur::ImageBlur(&srcObj, &dstObj, option.kernelSize))
					return;

				std::string dstFilename =
					(outputPath / ("blur_" + std::filesystem::path(file).filename().string())).string();

				cv::imwrite(dstFilename, dstObj.Mat());
			});

		if (workers.size() >= maxThreads)
		{
			for (auto& t : workers)
				t.join();
			workers.clear();
		}
	}

	for (auto& t : workers)
		t.join();

	auto end = std::chrono::high_resolution_clock::now();
	auto duration = std::chrono::duration_cast<std::chrono::milliseconds>(end - start);

	Logger::Instance().Log("blur images saved");
	std::string durationStr = std::to_string(duration.count());
	Logger::Instance().Log("Opencv Blur processing time : " + durationStr + "ms");
}

bool CAIVEXTESTDlg::GetImageFilesInFolder(
	const std::string& folder,
	std::vector<std::string>& files)
{
	files.clear();

	std::string searchPath = folder + "\\*.*";

	WIN32_FIND_DATAA fd;
	HANDLE hFind = FindFirstFileA(searchPath.c_str(), &fd);
	if (hFind == INVALID_HANDLE_VALUE)
		return false;

	do
	{
		if (fd.dwFileAttributes & FILE_ATTRIBUTE_DIRECTORY)
			continue;

		std::string name = fd.cFileName;

		std::string ext;
		size_t pos = name.find_last_of('.');
		if (pos != std::string::npos)
		{
			ext = name.substr(pos + 1);
			for (auto& c : ext) c = tolower(c);
		}

		if (ext == "bmp" || ext == "jpg" || ext == "jpeg" || ext == "png")
		{
			files.push_back(folder + "\\" + name);
		}

	} while (FindNextFileA(hFind, &fd));

	FindClose(hFind);
	return true;
}
