<!DOCTYPE html>
<html lang="en">
<head>
    <meta charset="UTF-8">
    <meta name="viewport" content="width=device-width, initial-scale=1.0">
    <title>Windows 11 Clone</title>
    <script src="https://cdn.tailwindcss.com"></script>
    <link href="https://cdnjs.cloudflare.com/ajax/libs/font-awesome/6.4.0/css/all.min.css" rel="stylesheet">
    <style>
        @import url('https://fonts.googleapis.com/css2?family=Segoe+UI:wght@300;400;600&display=swap');

        body {
            font-family: 'Segoe UI', sans-serif;
            overflow: hidden;
            user-select: none;
        }

        /* Custom Scrollbar */
        ::-webkit-scrollbar {
            width: 6px;
            height: 6px;
        }
        ::-webkit-scrollbar-track {
            background: transparent;
        }
        ::-webkit-scrollbar-thumb {
            background: rgba(100, 100, 100, 0.5);
            border-radius: 10px;
        }
        ::-webkit-scrollbar-thumb:hover {
            background: rgba(100, 100, 100, 0.8);
        }

        /* Glassmorphism Utilities */
        .glass {
            background: rgba(243, 244, 246, 0.65);
            backdrop-filter: blur(12px);
            -webkit-backdrop-filter: blur(12px);
            border: 1px solid rgba(255, 255, 255, 0.4);
        }
        .glass-dark {
            background: rgba(31, 41, 55, 0.75);
            backdrop-filter: blur(12px);
            -webkit-backdrop-filter: blur(12px);
            border: 1px solid rgba(255, 255, 255, 0.1);
        }
        .taskbar-glass {
            background: rgba(243, 244, 246, 0.85);
            backdrop-filter: blur(20px);
        }

        /* Desktop Icon Hover */
        .desktop-icon:hover {
            background-color: rgba(255, 255, 255, 0.1);
            border: 1px solid rgba(255, 255, 255, 0.2);
        }
        .desktop-icon.selected {
            background-color: rgba(255, 255, 255, 0.2);
            border: 1px solid rgba(255, 255, 255, 0.3);
        }

        /* Window Animations */
        .window-transition {
            transition: transform 0.2s cubic-bezier(0.1, 0.9, 0.2, 1), opacity 0.2s ease;
        }
        .window-opening {
            transform: scale(0.95);
            opacity: 0;
        }
        .window-open {
            transform: scale(1);
            opacity: 1;
        }
        .window-minimized {
            transform: scale(0.7) translateY(300px);
            opacity: 0;
            pointer-events: none;
        }

        /* Taskbar Item Active */
        .taskbar-item::after {
            content: '';
            position: absolute;
            bottom: 2px;
            left: 50%;
            transform: translateX(-50%);
            width: 6px;
            height: 3px;
            background-color: #3b82f6; /* Blue-500 */
            border-radius: 2px;
            opacity: 0;
            transition: width 0.2s;
        }
        .taskbar-item.open::after {
            opacity: 1;
        }
        .taskbar-item.active::after {
            width: 16px;
            background-color: #2563eb; /* Blue-600 */
        }

        /* App Specific Styles */
        .calc-btn:active {
            transform: scale(0.95);
        }
        
        /* Word Page Shadow */
        .word-page {
            box-shadow: 0 4px 6px -1px rgba(0, 0, 0, 0.1), 0 2px 4px -1px rgba(0, 0, 0, 0.06);
        }
    </style>
</head>
<body class="h-screen w-screen overflow-hidden bg-cover bg-center relative" 
      style="background-image: url('https://images.unsplash.com/photo-1633078654544-61b3455b9161?q=80&w=2535&auto=format&fit=crop');"
      onclick="handleDesktopClick(event)">

    <!-- Desktop Icons Area -->
    <div class="absolute top-0 left-0 p-2 grid grid-flow-col grid-rows-6 gap-2 h-[calc(100%-48px)] w-full z-0" id="desktop-area">
        
        <!-- Chrome Icon -->
        <div class="desktop-icon w-24 h-24 flex flex-col items-center justify-center rounded hover:bg-white/10 cursor-default transition-colors p-2"
             ondblclick="openApp('chrome')">
            <div class="w-12 h-12 bg-white rounded-full flex items-center justify-center shadow-md relative overflow-hidden">
                <i class="fab fa-chrome text-3xl text-blue-500"></i>
                <div class="absolute inset-0 bg-gradient-to-tr from-green-500/30 to-yellow-500/30 opacity-50"></div>
            </div>
            <span class="text-white text-xs mt-2 text-center text-shadow drop-shadow-md">Google Chrome</span>
        </div>

        <!-- Word Icon -->
        <div class="desktop-icon w-24 h-24 flex flex-col items-center justify-center rounded hover:bg-white/10 cursor-default transition-colors p-2"
             ondblclick="openApp('word')">
            <div class="w-12 h-12 bg-blue-700 rounded flex items-center justify-center shadow-md text-white font-bold text-2xl relative">
                W
                <div class="absolute top-0 left-0 w-full h-full bg-gradient-to-b from-white/20 to-transparent"></div>
            </div>
            <span class="text-white text-xs mt-2 text-center text-shadow drop-shadow-md">Word</span>
        </div>

        <!-- Paint Icon -->
        <div class="desktop-icon w-24 h-24 flex flex-col items-center justify-center rounded hover:bg-white/10 cursor-default transition-colors p-2"
             ondblclick="openApp('paint')">
             <div class="w-12 h-12 bg-gradient-to-br from-pink-400 to-purple-600 rounded flex items-center justify-center shadow-md text-white relative">
                <i class="fas fa-palette text-2xl"></i>
            </div>
            <span class="text-white text-xs mt-2 text-center text-shadow drop-shadow-md">Paint</span>
        </div>

        <!-- Calculator Icon -->
        <div class="desktop-icon w-24 h-24 flex flex-col items-center justify-center rounded hover:bg-white/10 cursor-default transition-colors p-2"
             ondblclick="openApp('calculator')">
             <div class="w-12 h-12 bg-gray-200 rounded flex items-center justify-center shadow-md text-gray-700 relative overflow-hidden">
                <i class="fas fa-calculator text-2xl"></i>
            </div>
            <span class="text-white text-xs mt-2 text-center text-shadow drop-shadow-md">Calculator</span>
        </div>

    </div>

    <!-- Windows Container -->
    <div id="windows-container" class="absolute inset-0 pointer-events-none z-10 overflow-hidden">
        <!-- Windows will be injected here -->
    </div>

    <!-- Start Menu -->
    <div id="start-menu" class="absolute bottom-14 left-1/2 transform -translate-x-1/2 w-[600px] h-[650px] glass rounded-lg shadow-2xl z-50 transition-all duration-300 translate-y-[120%] flex flex-col overflow-hidden">
        <!-- Search Bar -->
        <div class="p-6 pb-2">
            <div class="bg-white/50 border border-gray-300/50 rounded flex items-center px-4 py-2 shadow-sm">
                <i class="fas fa-search text-gray-500 mr-3"></i>
                <input type="text" placeholder="Type here to search" class="bg-transparent border-none outline-none text-sm w-full placeholder-gray-500">
            </div>
        </div>

        <!-- Pinned Apps -->
        <div class="px-8 py-4 flex-1">
            <div class="flex justify-between items-center mb-4">
                <h3 class="text-xs font-bold text-gray-700">Pinned</h3>
                <button class="text-xs bg-white/60 px-2 py-1 rounded border border-gray-200 shadow-sm">All apps &gt;</button>
            </div>
            <div class="grid grid-cols-6 gap-4">
                <!-- Chrome -->
                <button onclick="openApp('chrome'); toggleStartMenu()" class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-white rounded-full flex items-center justify-center mb-2 overflow-hidden shadow-sm">
                        <i class="fab fa-chrome text-lg text-blue-500"></i>
                    </div>
                    <span class="text-[10px] text-gray-700">Chrome</span>
                </button>
                <!-- Word -->
                <button onclick="openApp('word'); toggleStartMenu()" class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-blue-700 rounded flex items-center justify-center mb-2 text-white font-bold shadow-sm">W</div>
                    <span class="text-[10px] text-gray-700">Word</span>
                </button>
                <!-- Paint -->
                <button onclick="openApp('paint'); toggleStartMenu()" class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-gradient-to-br from-pink-400 to-purple-600 rounded flex items-center justify-center mb-2 text-white shadow-sm"><i class="fas fa-palette text-sm"></i></div>
                    <span class="text-[10px] text-gray-700">Paint</span>
                </button>
                <!-- Calc -->
                <button onclick="openApp('calculator'); toggleStartMenu()" class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-gray-200 rounded flex items-center justify-center mb-2 text-gray-700 shadow-sm"><i class="fas fa-calculator text-sm"></i></div>
                    <span class="text-[10px] text-gray-700">Calculator</span>
                </button>
                 <!-- Settings (Dummy) -->
                 <button class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-gray-500 rounded flex items-center justify-center mb-2 text-white shadow-sm"><i class="fas fa-cog text-sm"></i></div>
                    <span class="text-[10px] text-gray-700">Settings</span>
                </button>
                 <!-- Photos (Dummy) -->
                 <button class="flex flex-col items-center p-2 hover:bg-white/40 rounded transition">
                    <div class="w-8 h-8 bg-blue-400 rounded flex items-center justify-center mb-2 text-white shadow-sm"><i class="fas fa-images text-sm"></i></div>
                    <span class="text-[10px] text-gray-700">Photos</span>
                </button>
            </div>
        </div>

        <!-- Recommended (Dummy) -->
        <div class="px-8 py-4 flex-1">
             <div class="flex justify-between items-center mb-2">
                <h3 class="text-xs font-bold text-gray-700">Recommended</h3>
                <button class="text-xs bg-white/60 px-2 py-1 rounded border border-gray-200 shadow-sm">More &gt;</button>
            </div>
            <div class="grid grid-cols-2 gap-2">
                <div class="flex items-center p-2 hover:bg-white/40 rounded cursor-pointer">
                    <i class="fas fa-file-word text-blue-700 text-lg mr-3"></i>
                    <div class="flex flex-col">
                        <span class="text-xs text-gray-800">Resume.docx</span>
                        <span class="text-[10px] text-gray-500">2h ago</span>
                    </div>
                </div>
                <div class="flex items-center p-2 hover:bg-white/40 rounded cursor-pointer">
                    <i class="fas fa-image text-purple-600 text-lg mr-3"></i>
                    <div class="flex flex-col">
                        <span class="text-xs text-gray-800">Project_Design.png</span>
                        <span class="text-[10px] text-gray-500">Yesterday</span>
                    </div>
                </div>
            </div>
        </div>

        <!-- User Profile & Power -->
        <div class="bg-black/5 backdrop-blur-sm p-4 flex justify-between items-center border-t border-gray-300/30">
            <div class="flex items-center hover:bg-white/40 px-2 py-1 rounded cursor-pointer transition">
                <div class="w-8 h-8 bg-gray-600 rounded-full flex items-center justify-center text-white mr-2">
                    <i class="fas fa-user text-xs"></i>
                </div>
                <span class="text-xs font-semibold text-gray-700">User</span>
            </div>
            <button class="w-8 h-8 hover:bg-white/40 rounded flex items-center justify-center text-gray-700 transition" onclick="window.location.reload()">
                <i class="fas fa-power-off"></i>
            </button>
        </div>
    </div>


    <!-- Taskbar -->
    <div class="absolute bottom-0 w-full h-12 taskbar-glass flex justify-between items-center px-4 z-50 border-t border-white/20">
        <!-- Widgets Area (Left) -->
        <div class="w-1/3 hidden md:flex">
            <div class="hover:bg-white/30 p-1 px-2 rounded transition cursor-pointer flex items-center">
                <i class="fas fa-cloud-sun text-yellow-500 mr-2"></i>
                <div class="flex flex-col">
                    <span class="text-xs font-semibold text-gray-700">72°F</span>
                    <span class="text-[10px] text-red-500">Sunny</span>
                </div>
            </div>
        </div>

        <!-- Center Icons -->
        <div class="flex items-center justify-center space-x-1 h-full relative">
            <!-- Start Button -->
            <button class="taskbar-item w-10 h-10 flex items-center justify-center hover:bg-white/40 rounded transition relative group" onclick="toggleStartMenu()">
                <i class="fab fa-windows text-blue-600 text-xl"></i>
            </button>

            <!-- Search -->
            <button class="taskbar-item w-10 h-10 flex items-center justify-center hover:bg-white/40 rounded transition relative hidden sm:flex">
                <i class="fas fa-search text-gray-700 text-lg"></i>
            </button>

            <!-- Task View -->
            <button class="taskbar-item w-10 h-10 flex items-center justify-center hover:bg-white/40 rounded transition relative hidden sm:flex">
                <div class="w-4 h-4 border-2 border-gray-600 rounded-sm flex relative">
                    <div class="absolute -right-2 -top-1 w-3 h-3 bg-gray-400 rounded-sm border border-white"></div>
                </div>
            </button>

            <!-- Divider -->
            <div class="w-[1px] h-6 bg-gray-400/30 mx-1"></div>

            <!-- App Icons (Dynamic) -->
            <div id="taskbar-apps" class="flex space-x-1">
                <!-- Icons injected here -->
            </div>
        </div>

        <!-- System Tray (Right) -->
        <div class="w-1/3 flex justify-end items-center space-x-2">
            <div class="hover:bg-white/30 p-1 rounded transition cursor-pointer">
                <i class="fas fa-chevron-up text-xs text-gray-600"></i>
            </div>
            <div class="hover:bg-white/30 p-1 px-2 rounded transition cursor-pointer flex items-center space-x-2">
                <i class="fas fa-wifi text-xs text-gray-700"></i>
                <i class="fas fa-volume-up text-xs text-gray-700"></i>
                <i class="fas fa-battery-full text-xs text-gray-700"></i>
            </div>
            <div class="hover:bg-white/30 p-1 px-2 rounded transition cursor-pointer flex flex-col items-end justify-center ml-2" onclick="toggleCalendar()">
                <span id="clock-time" class="text-xs font-semibold text-gray-700 leading-none mb-[2px]">10:00 AM</span>
                <span id="clock-date" class="text-[10px] text-gray-600 leading-none">11/21/2025</span>
            </div>
             <!-- Show Desktop (Corner) -->
             <div class="w-1 h-full border-l border-gray-300/50 ml-2 hover:bg-white/30 cursor-pointer" onclick="minimizeAll()"></div>
        </div>
    </div>

    <script>
        // --- State ---
        let zIndexCounter = 100;
        let openWindows = {}; // { id: { title, iconClass, isMinimized, isMaximized, appType } }
        
        // --- App Configurations ---
        const apps = {
            'chrome': {
                title: 'New Tab - Google Chrome',
                iconHtml: '<i class="fab fa-chrome text-lg text-blue-500"></i>',
                width: 800,
                height: 600,
                content: `
                    <div class="flex flex-col h-full bg-white">
                        <!-- Chrome Tabs & Toolbar -->
                        <div class="bg-gray-200 pt-2 px-2 flex items-end space-x-2">
                            <div class="bg-white rounded-t-lg px-3 py-2 flex items-center space-x-2 text-xs max-w-[200px] shadow-sm relative">
                                <i class="fab fa-google text-gray-500"></i>
                                <span class="truncate">New Tab</span>
                                <i class="fas fa-times ml-2 text-gray-400 hover:text-gray-600 cursor-pointer p-1 rounded-full hover:bg-gray-200"></i>
                            </div>
                            <div class="p-2 hover:bg-gray-300 rounded transition cursor-pointer"><i class="fas fa-plus text-xs text-gray-600"></i></div>
                        </div>
                        <div class="bg-white border-b border-gray-200 p-2 flex items-center space-x-3">
                            <div class="flex space-x-3 text-gray-500">
                                <i class="fas fa-arrow-left hover:bg-gray-100 p-1 rounded-full cursor-pointer"></i>
                                <i class="fas fa-arrow-right hover:bg-gray-100 p-1 rounded-full cursor-pointer opacity-50"></i>
                                <i class="fas fa-redo hover:bg-gray-100 p-1 rounded-full cursor-pointer"></i>
                            </div>
                            <div class="bg-gray-100 rounded-full px-4 py-1.5 flex-1 text-sm text-gray-700 flex items-center">
                                <i class="fas fa-lock text-xs text-gray-500 mr-2"></i>
                                <input type="text" value="https://www.google.com" class="bg-transparent border-none outline-none w-full" readonly>
                                <i class="fas fa-star text-gray-400 cursor-pointer hover:text-blue-500"></i>
                            </div>
                            <div class="flex items-center space-x-3 text-gray-500">
                                <i class="fas fa-user-circle text-xl cursor-pointer"></i>
                                <i class="fas fa-ellipsis-v cursor-pointer p-1 hover:bg-gray-100 rounded-full"></i>
                            </div>
                        </div>
                        <!-- Chrome Content -->
                        <div class="flex-1 bg-white flex flex-col items-center justify-center overflow-auto relative" id="chrome-body">
                            <div class="flex flex-col items-center -mt-20">
                                <h1 class="text-7xl font-bold text-gray-500 mb-8"><span class="text-blue-500">G</span><span class="text-red-500">o</span><span class="text-yellow-500">o</span><span class="text-blue-500">g</span><span class="text-green-500">l</span><span class="text-red-500">e</span></h1>
                                <div class="w-[500px] border border-gray-200 rounded-full px-4 py-3 shadow-sm hover:shadow-md transition flex items-center">
                                    <i class="fas fa-search text-gray-400 mr-3"></i>
                                    <input type="text" class="flex-1 outline-none text-gray-700" placeholder="Search Google or type a URL" onkeydown="handleChromeSearch(event, this)">
                                    <i class="fas fa-microphone text-blue-500 cursor-pointer"></i>
                                </div>
                                <div class="flex space-x-4 mt-6">
                                    <button class="bg-gray-50 text-sm text-gray-600 px-4 py-2 rounded hover:border hover:border-gray-300 border border-transparent">Google Search</button>
                                    <button class="bg-gray-50 text-sm text-gray-600 px-4 py-2 rounded hover:border hover:border-gray-300 border border-transparent">I'm Feeling Lucky</button>
                                </div>
                            </div>
                        </div>
                    </div>
                `
            },
            'word': {
                title: 'Document1 - Word',
                iconHtml: '<div class="w-5 h-5 bg-blue-700 rounded flex items-center justify-center text-white font-bold text-xs">W</div>',
                width: 700,
                height: 800,
                content: `
                    <div class="flex flex-col h-full bg-[#f3f2f1]">
                         <!-- Word Ribbon -->
                        <div class="bg-blue-700 text-white px-4 py-1 text-xs flex items-center justify-between">
                             <div class="flex space-x-4">
                                <span>File</span>
                                <span class="font-semibold underline decoration-2">Home</span>
                                <span>Insert</span>
                                <span>Layout</span>
                                <span>View</span>
                             </div>
                             <span>Sign In</span>
                        </div>
                        <div class="bg-white border-b border-gray-300 p-2 flex items-center space-x-4 shadow-sm overflow-x-auto">
                            <div class="flex items-center space-x-1 border-r border-gray-300 pr-4">
                                <button class="p-1 hover:bg-gray-200 rounded" title="Paste"><i class="fas fa-paste text-lg text-gray-600"></i></button>
                            </div>
                            <div class="flex items-center space-x-1 border-r border-gray-300 pr-4">
                                <select class="text-xs border border-gray-300 rounded p-1 w-24"><option>Calibri</option><option>Arial</option><option>Times New Roman</option></select>
                                <select class="text-xs border border-gray-300 rounded p-1 w-12"><option>11</option><option>12</option><option>14</option><option>24</option></select>
                                <button class="w-6 h-6 hover:bg-gray-200 rounded font-bold" onclick="document.execCommand('bold')">B</button>
                                <button class="w-6 h-6 hover:bg-gray-200 rounded italic" onclick="document.execCommand('italic')">I</button>
                                <button class="w-6 h-6 hover:bg-gray-200 rounded underline" onclick="document.execCommand('underline')">U</button>
                            </div>
                             <div class="flex items-center space-x-1">
                                <button class="w-6 h-6 hover:bg-gray-200 rounded flex items-center justify-center" onclick="document.execCommand('justifyLeft')"><i class="fas fa-align-left text-xs"></i></button>
                                <button class="w-6 h-6 hover:bg-gray-200 rounded flex items-center justify-center" onclick="document.execCommand('justifyCenter')"><i class="fas fa-align-center text-xs"></i></button>
                                <button class="w-6 h-6 hover:bg-gray-200 rounded flex items-center justify-center" onclick="document.execCommand('justifyRight')"><i class="fas fa-align-right text-xs"></i></button>
                            </div>
                        </div>
                        <!-- Word Document -->
                        <div class="flex-1 overflow-auto p-8 flex justify-center cursor-text" onclick="document.getElementById('word-editor').focus()">
                            <div id="word-editor" class="bg-white word-page w-[595px] min-h-[842px] p-12 outline-none text-sm text-gray-800" contenteditable="true">
                                <h1 class="text-2xl font-bold mb-4 text-blue-600">Welcome to Word</h1>
                                <p>Type your text here. You can use the toolbar above to format your text.</p>
                                <br>
                                <ul>
                                    <li>- Try making text <b>bold</b></li>
                                    <li>- Or <i>italic</i></li>
                                </ul>
                            </div>
                        </div>
                        <div class="bg-blue-700 text-white text-[10px] px-2 py-0.5 flex justify-between">
                            <span>Page 1 of 1</span>
                            <span>100%</span>
                        </div>
                    </div>
                `
            },
            'paint': {
                title: 'Untitled - Paint',
                iconHtml: '<div class="w-5 h-5 bg-gradient-to-br from-pink-400 to-purple-600 rounded flex items-center justify-center text-white text-xs"><i class="fas fa-palette"></i></div>',
                width: 800,
                height: 600,
                initFunc: 'initPaint',
                content: `
                    <div class="flex flex-col h-full bg-gray-100">
                        <!-- Paint Ribbon -->
                        <div class="bg-white border-b border-gray-200 p-2 flex items-center justify-between space-x-4">
                            <div class="flex items-center space-x-4">
                                <div class="flex flex-col items-center border-r border-gray-200 pr-4">
                                    <span class="text-xs text-gray-500 mb-1">Brushes</span>
                                    <div class="flex space-x-1">
                                         <button class="p-1 hover:bg-blue-100 rounded border border-transparent hover:border-blue-300" onclick="setBrushSize(2)"><div class="w-1 h-1 bg-black rounded-full"></div></button>
                                         <button class="p-1 hover:bg-blue-100 rounded border border-transparent hover:border-blue-300" onclick="setBrushSize(5)"><div class="w-2 h-2 bg-black rounded-full"></div></button>
                                         <button class="p-1 hover:bg-blue-100 rounded border border-transparent hover:border-blue-300" onclick="setBrushSize(10)"><div class="w-3 h-3 bg-black rounded-full"></div></button>
                                    </div>
                                </div>
                                <div class="flex flex-col items-center">
                                     <span class="text-xs text-gray-500 mb-1">Colors</span>
                                     <div class="grid grid-cols-5 gap-1">
                                         <div class="w-4 h-4 bg-black cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('black')"></div>
                                         <div class="w-4 h-4 bg-red-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('red')"></div>
                                         <div class="w-4 h-4 bg-green-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('green')"></div>
                                         <div class="w-4 h-4 bg-blue-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('blue')"></div>
                                         <div class="w-4 h-4 bg-yellow-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('yellow')"></div>
                                         <div class="w-4 h-4 bg-white cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('white')"></div>
                                         <div class="w-4 h-4 bg-purple-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('purple')"></div>
                                         <div class="w-4 h-4 bg-orange-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('orange')"></div>
                                         <div class="w-4 h-4 bg-pink-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('pink')"></div>
                                         <div class="w-4 h-4 bg-gray-500 cursor-pointer border border-gray-300 hover:scale-110" onclick="setColor('gray')"></div>
                                     </div>
                                </div>
                            </div>
                            <button class="text-xs bg-gray-200 px-3 py-1 rounded hover:bg-gray-300" onclick="clearCanvas()">Clear</button>
                        </div>
                        <div class="flex-1 overflow-auto bg-gray-200 p-4 flex justify-center relative">
                             <canvas id="paint-canvas" width="600" height="400" class="bg-white shadow-md cursor-crosshair"></canvas>
                        </div>
                        <div class="bg-gray-100 border-t border-gray-200 text-xs px-2 py-1 text-gray-600">
                            600 x 400px
                        </div>
                    </div>
                `
            },
            'calculator': {
                title: 'Calculator',
                iconHtml: '<div class="w-5 h-5 bg-gray-200 rounded flex items-center justify-center text-gray-700 text-xs"><i class="fas fa-calculator"></i></div>',
                width: 320,
                height: 480,
                content: `
                    <div class="flex flex-col h-full bg-[#f3f3f3]">
                        <div class="flex justify-between items-center p-2">
                             <i class="fas fa-bars text-gray-600 p-2 hover:bg-gray-200 rounded cursor-pointer"></i>
                             <span class="font-bold text-sm text-gray-700">Standard</span>
                             <i class="fas fa-history text-gray-600 p-2 hover:bg-gray-200 rounded cursor-pointer"></i>
                        </div>
                        <div class="flex-1 flex flex-col p-1">
                            <div class="flex-1 flex items-end justify-end px-4 pb-2">
                                <div class="text-4xl font-bold text-gray-800" id="calc-display">0</div>
                            </div>
                            <div class="grid grid-cols-4 gap-1 h-2/3">
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-sm" onclick="calcInput('%')">%</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-sm" onclick="calcInput('CE')">CE</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-sm" onclick="calcInput('C')">C</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-sm" onclick="calcInput('DEL')"><i class="fas fa-backspace"></i></button>

                                <button class="calc-btn bg-white hover:bg-gray-50 rounded text-sm" onclick="calcInput('1/x')">1/x</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded text-sm" onclick="calcInput('sq')">x²</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded text-sm" onclick="calcInput('sqrt')">√</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-lg" onclick="calcInput('/')">÷</button>

                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('7')">7</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('8')">8</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('9')">9</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-lg" onclick="calcInput('*')">×</button>

                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('4')">4</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('5')">5</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('6')">6</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-lg" onclick="calcInput('-')">-</button>

                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('1')">1</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('2')">2</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('3')">3</button>
                                <button class="calc-btn bg-gray-100 hover:bg-white rounded text-lg" onclick="calcInput('+')">+</button>

                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('neg')">+/-</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('0')">0</button>
                                <button class="calc-btn bg-white hover:bg-gray-50 rounded font-bold text-lg" onclick="calcInput('.')">.</button>
                                <button class="calc-btn bg-blue-500 hover:bg-blue-600 text-white rounded text-lg" onclick="calcInput('=')">=</button>
                            </div>
                        </div>
                    </div>
                `
            }
        };

        // --- Core Functions ---

        function updateClock() {
            const now = new Date();
            const time = now.toLocaleTimeString([], { hour: 'numeric', minute: '2-digit' });
            const date = now.toLocaleDateString();
            document.getElementById('clock-time').innerText = time;
            document.getElementById('clock-date').innerText = date;
        }
        setInterval(updateClock, 1000);
        updateClock();

        function toggleStartMenu() {
            const menu = document.getElementById('start-menu');
            const btn = document.querySelector('.fa-windows').parentElement;
            
            if (menu.classList.contains('translate-y-[120%]')) {
                // Open
                menu.classList.remove('translate-y-[120%]');
                menu.classList.add('translate-y-0');
                btn.classList.add('bg-white/20');
            } else {
                // Close
                menu.classList.add('translate-y-[120%]');
                menu.classList.remove('translate-y-0');
                btn.classList.remove('bg-white/20');
            }
        }

        function handleDesktopClick(e) {
            // Deselect icons if clicked on background
            if(e.target === document.body || e.target.id === 'desktop-area') {
                 document.querySelectorAll('.desktop-icon').forEach(el => el.classList.remove('selected'));
                 // Close start menu if clicked outside
                 if (!document.getElementById('start-menu').classList.contains('translate-y-[120%]')) {
                     toggleStartMenu();
                 }
            }
        }

        document.querySelectorAll('.desktop-icon').forEach(icon => {
            icon.addEventListener('click', (e) => {
                e.stopPropagation();
                document.querySelectorAll('.desktop-icon').forEach(el => el.classList.remove('selected'));
                icon.classList.add('selected');
            });
        });

        // --- Window Management ---

        function openApp(appId) {
            const config = apps[appId];
            const id = appId + '-' + Date.now();
            
            // Create Window HTML
            const win = document.createElement('div');
            win.id = id;
            win.className = `absolute flex flex-col bg-white rounded-lg shadow-2xl border border-gray-400/30 overflow-hidden window-transition window-opening`;
            win.style.width = config.width + 'px';
            win.style.height = config.height + 'px';
            win.style.top = '10%';
            win.style.left = '15%';
            win.style.zIndex = ++zIndexCounter;
            win.onmousedown = () => bringToFront(id);

            // Title Bar
            win.innerHTML = `
                <div class="h-8 bg-gray-200/50 flex justify-between items-center select-none backdrop-blur-md" onmousedown="startDrag(event, '${id}')">
                    <div class="flex items-center pl-3 text-xs text-gray-700 pointer-events-none">
                        ${config.iconHtml}
                        <span class="ml-2 font-semibold">${config.title}</span>
                    </div>
                    <div class="flex h-full">
                         <button class="w-10 hover:bg-gray-300/50 flex items-center justify-center text-gray-600 text-xs transition" onclick="minimizeWindow('${id}')"><i class="fas fa-minus"></i></button>
                         <button class="w-10 hover:bg-gray-300/50 flex items-center justify-center text-gray-600 text-xs transition" onclick="maximizeWindow('${id}')"><i class="far fa-square"></i></button>
                         <button class="w-10 hover:bg-red-500 hover:text-white flex items-center justify-center text-gray-600 text-xs transition rounded-tr-lg" onclick="closeWindow('${id}')"><i class="fas fa-times"></i></button>
                    </div>
                </div>
                <div class="flex-1 relative overflow-hidden pointer-events-auto">
                    ${config.content}
                </div>
            `;

            document.getElementById('windows-container').appendChild(win);
            
            // Add to Taskbar
            const taskbarItem = document.createElement('button');
            taskbarItem.id = 'tb-' + id;
            taskbarItem.className = 'taskbar-item w-10 h-10 flex items-center justify-center hover:bg-white/40 rounded transition relative open active';
            taskbarItem.innerHTML = config.iconHtml;
            taskbarItem.onclick = () => toggleWindow(id);
            document.getElementById('taskbar-apps').appendChild(taskbarItem);

            // Register State
            openWindows[id] = {
                minimized: false,
                maximized: false,
                originalRect: { width: config.width, height: config.height, top: 100, left: 100 },
                appId: appId
            };

            // Trigger Animation
            setTimeout(() => {
                win.classList.remove('window-opening');
                win.classList.add('window-open');
            }, 10);

            // Init App Logic if exists
            if (config.initFunc && window[config.initFunc]) {
                setTimeout(() => window[config.initFunc](win), 50);
            }
        }

        function closeWindow(id) {
            const win = document.getElementById(id);
            win.classList.remove('window-open');
            win.classList.add('window-opening'); // reverse animation style
            win.style.opacity = 0;
            
            setTimeout(() => {
                win.remove();
                document.getElementById('tb-' + id).remove();
                delete openWindows[id];
            }, 200);
        }

        function minimizeWindow(id) {
            const win = document.getElementById(id);
            win.classList.remove('window-open');
            win.classList.add('window-minimized');
            openWindows[id].minimized = true;
            document.getElementById('tb-' + id).classList.remove('active');
        }

        function restoreWindow(id) {
            const win = document.getElementById(id);
            win.classList.remove('window-minimized');
            win.classList.add('window-open');
            openWindows[id].minimized = false;
            bringToFront(id);
        }

        function toggleWindow(id) {
            if (openWindows[id].minimized) {
                restoreWindow(id);
            } else {
                // If it's already focused, minimize it. If not, focus it.
                if (document.getElementById(id).style.zIndex == zIndexCounter) {
                    minimizeWindow(id);
                } else {
                    bringToFront(id);
                }
            }
        }

        function maximizeWindow(id) {
            const win = document.getElementById(id);
            const state = openWindows[id];
            
            if (!state.maximized) {
                // Save current pos
                state.originalRect = {
                    top: win.style.top,
                    left: win.style.left,
                    width: win.style.width,
                    height: win.style.height
                };
                
                win.style.transition = 'all 0.2s ease';
                win.style.top = '0px';
                win.style.left = '0px';
                win.style.width = '100%';
                win.style.height = 'calc(100% - 48px)'; // Minus taskbar
                win.style.borderRadius = '0';
                state.maximized = true;
                
                // Update resize if paint
                if(state.appId === 'paint') resizeCanvas();

            } else {
                win.style.top = state.originalRect.top;
                win.style.left = state.originalRect.left;
                win.style.width = state.originalRect.width;
                win.style.height = state.originalRect.height;
                win.style.borderRadius = '0.5rem';
                state.maximized = false;
                
                // Update resize if paint
                if(state.appId === 'paint') resizeCanvas();
            }
            
            setTimeout(() => { win.style.transition = ''; }, 200);
        }

        function bringToFront(id) {
            const win = document.getElementById(id);
            win.style.zIndex = ++zIndexCounter;
            
            // Update taskbar active states
            document.querySelectorAll('.taskbar-item').forEach(el => el.classList.remove('active'));
            document.getElementById('tb-' + id).classList.add('active');
            
            if (openWindows[id].minimized) {
                restoreWindow(id);
            }
        }

        function minimizeAll() {
             Object.keys(openWindows).forEach(id => {
                 if (!openWindows[id].minimized) minimizeWindow(id);
             });
        }

        // --- Dragging Logic ---
        let isDragging = false;
        let currentWindow = null;
        let dragOffsetX = 0;
        let dragOffsetY = 0;

        function startDrag(e, id) {
            // Don't drag if maximized
            if (openWindows[id].maximized) return;

            isDragging = true;
            currentWindow = document.getElementById(id);
            const rect = currentWindow.getBoundingClientRect();
            dragOffsetX = e.clientX - rect.left;
            dragOffsetY = e.clientY - rect.top;
            
            bringToFront(id);
        }

        window.addEventListener('mousemove', (e) => {
            if (isDragging && currentWindow) {
                e.preventDefault();
                let newX = e.clientX - dragOffsetX;
                let newY = e.clientY - dragOffsetY;
                
                // Snapping / Boundaries (Optional, keeping it simple)
                if (newY < 0) newY = 0;
                
                currentWindow.style.left = newX + 'px';
                currentWindow.style.top = newY + 'px';
            }
        });

        window.addEventListener('mouseup', () => {
            isDragging = false;
            currentWindow = null;
        });

        // --- App Logic: Paint ---
        let ctx, canvas;
        let painting = false;
        let brushColor = 'black';
        let brushSize = 2;

        function initPaint(win) {
            canvas = win.querySelector('#paint-canvas');
            ctx = canvas.getContext('2d');
            
            // Handle mouse events relative to canvas
            canvas.addEventListener('mousedown', startPosition);
            canvas.addEventListener('mouseup', finishedPosition);
            canvas.addEventListener('mousemove', draw);
            canvas.addEventListener('mouseleave', finishedPosition);
        }

        function startPosition(e) {
            painting = true;
            draw(e);
        }

        function finishedPosition() {
            painting = false;
            ctx.beginPath();
        }

        function draw(e) {
            if (!painting) return;
            const rect = canvas.getBoundingClientRect();
            ctx.lineWidth = brushSize;
            ctx.lineCap = 'round';
            ctx.strokeStyle = brushColor;

            ctx.lineTo(e.clientX - rect.left, e.clientY - rect.top);
            ctx.stroke();
            ctx.beginPath();
            ctx.moveTo(e.clientX - rect.left, e.clientY - rect.top);
        }

        function setColor(color) { brushColor = color; }
        function setBrushSize(size) { brushSize = size; }
        function clearCanvas() { ctx.clearRect(0, 0, canvas.width, canvas.height); }
        function resizeCanvas() {
            // Simply keeps context, in a real app we'd copy image data.
            // For this simplified clone, resizing might clear canvas or we keep fixed size.
            // We kept fixed size canvas in a scrollable div for simplicity.
        }

        // --- App Logic: Calculator ---
        let calcVal = '0';
        let calcPendingOp = null;
        let calcPrevVal = null;

        function calcInput(val) {
            const display = document.querySelector('.window-open #calc-display') || document.querySelector('#windows-container div:last-child #calc-display'); // Get active calc
            if (!display) return;

            if (!isNaN(val) || val === '.') {
                if (calcVal === '0' && val !== '.') calcVal = val;
                else calcVal += val;
            } else {
                switch(val) {
                    case 'C': calcVal = '0'; calcPrevVal = null; calcPendingOp = null; break;
                    case 'CE': calcVal = '0'; break;
                    case 'DEL': calcVal = calcVal.slice(0, -1) || '0'; break;
                    case 'neg': calcVal = String(-parseFloat(calcVal)); break;
                    case '+': case '-': case '*': case '/': 
                        calcPrevVal = parseFloat(calcVal);
                        calcVal = '0';
                        calcPendingOp = val;
                        break;
                    case '=':
                        if (calcPendingOp && calcPrevVal !== null) {
                            const curr = parseFloat(calcVal);
                            let res = 0;
                            if (calcPendingOp === '+') res = calcPrevVal + curr;
                            if (calcPendingOp === '-') res = calcPrevVal - curr;
                            if (calcPendingOp === '*') res = calcPrevVal * curr;
                            if (calcPendingOp === '/') res = calcPrevVal / curr;
                            calcVal = String(res);
                            calcPendingOp = null;
                            calcPrevVal = null;
                        }
                        break;
                    case 'sq': calcVal = String(Math.pow(parseFloat(calcVal), 2)); break;
                    case 'sqrt': calcVal = String(Math.sqrt(parseFloat(calcVal))); break;
                    case '1/x': calcVal = String(1 / parseFloat(calcVal)); break;
                }
            }
            display.innerText = calcVal.substring(0, 12); // Limit length
        }

        // --- App Logic: Chrome ---
        function handleChromeSearch(e, input) {
            if (e.key === 'Enter') {
                const query = input.value;
                const body = input.closest('#chrome-body');
                // Simulate loading then results
                body.innerHTML = `
                    <div class="flex flex-col items-center justify-center h-full">
                        <div class="animate-spin rounded-full h-8 w-8 border-b-2 border-blue-500 mb-4"></div>
                        <p class="text-gray-500">Searching Google for "${query}"...</p>
                    </div>
                `;
                setTimeout(() => {
                     body.innerHTML = `
                        <div class="w-full h-full p-8 overflow-auto bg-white text-left">
                             <div class="max-w-3xl mx-auto">
                                <div class="flex items-center mb-6">
                                    <h1 class="text-xl text-blue-600 font-medium">Google</h1>
                                    <input type="text" value="${query}" class="ml-4 flex-1 border rounded-full px-4 py-1 shadow-sm text-sm">
                                </div>
                                <p class="text-xs text-gray-400 mb-4">About 1,200,000 results (0.42 seconds)</p>
                                
                                <div class="mb-6">
                                    <h3 class="text-lg text-blue-800 hover:underline cursor-pointer">${query} - Wikipedia</h3>
                                    <p class="text-green-700 text-xs mb-1">https://en.wikipedia.org/wiki/${query}</p>
                                    <p class="text-sm text-gray-600">This is a simulated search result page for the term <b>${query}</b>. In a real environment, this would connect to a search engine.</p>
                                </div>
                                 <div class="mb-6">
                                    <h3 class="text-lg text-blue-800 hover:underline cursor-pointer">Images for ${query}</h3>
                                    <div class="flex space-x-2 mt-2">
                                        <div class="w-32 h-20 bg-gray-200 rounded"></div>
                                        <div class="w-32 h-20 bg-gray-200 rounded"></div>
                                        <div class="w-32 h-20 bg-gray-200 rounded"></div>
                                    </div>
                                </div>
                                <div class="mb-6">
                                    <h3 class="text-lg text-blue-800 hover:underline cursor-pointer">Top stories about ${query}</h3>
                                    <p class="text-sm text-gray-600">News and updates regarding your search query appear here.</p>
                                </div>
                             </div>
                        </div>
                     `;
                }, 1000);
            }
        }

    </script>
</body>
</html>
