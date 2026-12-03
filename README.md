<a href="https://www.youtube.com/watch?v=LugrFo-gq1M">
  <img src="https://media.giphy.com/media/v1.Y2lkPTc5MGI3NjExdWc1enRsc294dzg5a2FtNmpvbDBhejRwd2VueTY4dW53MDJsMHRicSZlcD12MV9pbnRlcm5hbF9naWZfYnlfaWQmY3Q9Zw/Rbvh69Ofg2NdGfMrGM/source.gif">
</a>

# 0xraphael.com | AI Engineer & Data Analyst Portfolio

Welcome to my AI Engineer & Data Analyst Portfolio, a visually engaging showcase of my skills and projects. This portfolio, deployed at [0xraphael.com](https://0xraphael.com/), features the **V3.5** version — showcasing IoT vehicle telemetry & autonomous solar crypto mining systems, AI agent development, RAG/GraphRAG pipelines, 3D WebGL CFD/physics simulations, full-stack web apps, and business intelligence solutions.

## Purpose

The primary goal of this portfolio is to present my proficiency in AI engineering, data analysis, and full-stack development. I specialize in building production-grade AI agent systems, RAG pipelines, knowledge graphs, and cloud-native applications — while maintaining deep expertise in data visualization, automation, and business intelligence.

## Table of Contents

- [Overview](#overview)
- [Features](#features)
- [Skills and Technologies](#skills-and-technologies)
- [Projects Highlight](#projects-highlight)
- [Technologies (Portfolio Stack)](#technologies-portfolio-stack)
- [Installation](#installation)
- [Usage](#usage)
- [Bugs & Fixes](#bugs--fixes)
- [Contributing](#contributing)
- [License](#license)
- [Contact](#contact)
- [Version History](#version-history)

## Overview

Built with React-Three-Fiber and Tailwind CSS, this portfolio provides an interactive and visually appealing 3D experience. It features 60+ technology icons rendered as interactive 3D icosahedrons with category-based filtering, image carousels for project showcases, glassmorphism UI effects, and full English/Spanish language support.

## Features

- **Interactive 3D Elements:** Powered by React-Three-Fiber with 3D icosahedron technology balls, category-colored surfaces, and animated backgrounds.
- **60+ Technology Icons:** Organized into 11 categories (AI & ML, Data Science, Databases, Web Dev, Cloud & DevOps, BI & Spreadsheets, Automation, Mechanical Engineering, IoT & Embedded, Other) with interactive filtering.
- **Recruiter Category Filter Pills on Projects:** Interactive domain filtering across 8 engineering & tech categories (*All Projects, IoT & Embedded Systems, AI/Agents & RAG, Mechanical Eng./CAD & CFD, Full-Stack & 3D WebGL, Databases/Vector & Cloud, Data Science/BI & Analytics, Automation & Scripting*) with live project counts and EN/ES localization, matching the 3D technology balls palette.
- **Any-Screen-Width Mobile-Responsive Project Grid & Touch Carousels:** Fluid 1 / 2 / 3-column CSS Grid across `320px+` mobile phones, tablets, laptops, and ultra-wide monitors, featuring touch-swipeable multi-image carousels (up to 16 slides with `1 / N` counter badge), expandable technical descriptions, and live 3D dashboard / GitHub / HuggingFace action buttons.
- **Multi-Language Support:** Full English/Spanish localization with dynamic language switching across all content.
- **Glassmorphism & Orb Animations:** Dark orb card effects, animated gradient backgrounds, and glassmorphism transparency across About, Feedbacks, and Contact sections.
- **Responsive Design:** Tailwind CSS with mobile-optimized 3D rendering, disabled heavy animations on mobile for performance.
- **Stars Background:** Animated star field in the hero section.
- **Detailed Project Showcase:** Curated by engineering difficulty, architecture depth, and real-world impact.

## Skills and Technologies

### AI & ML
- **LLM Agent Systems:** Production-grade RAG and GraphRAG pipelines (LightRAG, LangGraph)
- **AI Models & APIs:** OpenAI (GPT-4o, embeddings), Anthropic Claude, Google Gemini Vision, DeepSeek, Gemma, Qwen, Kimi, GLM-V OCR
- **ML Frameworks:** TensorFlow, PyTorch, Keras, Scikit-Learn, Scikit-image, CUDA
- **Local AI:** Ollama, LM Studio, ComfyUI, MCP
- **Specialized:** MiroFish (multi-agent prediction), Midjourney, HuggingFace

### Databases & Vector Stores
- **Relational:** PostgreSQL (+pgvector), MySQL, SQL Server
- **Graph:** Neo4j
- **Vector:** Milvus, Pinecone, Qdrant, NanoVectorDB, ChromaDB
- **Cloud:** Supabase, Neon DB

### Data Science & Visualization
- **Python:** Pandas, NumPy, SciPy, Matplotlib, Seaborn, Plotly
- **BI Tools:** Tableau, Power BI, Looker Studio, Google Analytics
- **Spreadsheets:** Excel (VLookup, Pivot Tables, Power Query, VBA), Google Sheets, Google Apps Script

### Web Development
- **Frontend:** React, Three.js, Vue.js, Tailwind CSS, HTML, CSS, JavaScript, TypeScript, Vite
- **Backend:** Node.js, Flask, FastAPI, Streamlit

### Cloud & DevOps
- **AWS:** ECS, ECR, EC2, S3, Route 53, ALB, CloudFront, RDS
- **Auth:** Azure AD OAuth 2.0
- **Deployment:** Docker, Vercel, CI/CD pipelines
- **Version Control:** Git, GitHub

### Automation & Scraping
- **Tools:** Selenium, Puppeteer, Firecrawl, N8N, Zapier

### IoT & Embedded Systems
- **Platforms:** Arduino IDE & Controllers, Espressif (ESP32-S3/ESP8266), Microchip PIC
- **Languages:** C/C++

### Mechanical Engineering
- **CAD/CAE:** SOLIDWORKS (CSWA Certified), Autodesk Inventor, ANSYS
- **Analysis:** MATLAB, FEA, Fatigue Theory

### Blockchain & Crypto
- Solidity smart contracts, DeFi/DEXs, Rust algorithmic trading, ASIC mining

## Projects Highlight

### 1. Electric Delta-Kart IoT Telemetry — LilyGO T-SIM7672G 4G LTE + 3D R3F Dashboard
High-frequency single-vehicle IoT telemetry, **2× remote ESP-NOW ESP32 DevKit wireless nodes** (ACS758 Hall current + magnetic wheel speed / angular velocity), and a **React Three Fiber 3D + Dark Leaflet GPS dashboard** (`1x–1000x` progressive replay, Zoom 13–22) built for an Electric Delta-Kart on the **LilyGO T-SIM7672G V1.1 (`ESP32-S3-WROOM-1 MCN16R8`)** by **UTP × Colombia Racing Team (CRT)**. Features Quad-I2C + 1-Wire instrumentation: TI INA228/INA226 48V DC bus monitor (`V/A/W/Wh` @ 20Hz), Bosch BMI160 6-DOF IMU @ 30Hz with Rodrigues 3D gravity decomposition, Maxim DS3231 TCXO RTC + AT24C32 EEPROM, calibrated Sensirion SHT31-DIS (`-1.5°C` offset + Dew Point), waterproof M12 DS18B20 1-Wire probes, 32GB MicroSD blackbox, adaptive 4G LTE + Multi-GNSS Supabase sync, Power BI (`.pbip`) analytics, and SolidWorks 100%-infill PETG 38.4mm tube clamp CAD.
- [GitHub](https://github.com/0xrphl/iot-vehicle-telemetry) | [Live 3D Kart Telemetry](https://0xraphael.com/college/iot-vehicle-telemetry)

### 2. Solar Crypto Mining Farm — Autonomous Surplus Maximization Control
Autonomous ESP32-S3 system that scales Bitcoin mining (0–2001W, 4 miners, 16 profiles) to match real-time solar surplus — zero grid, ever. Reads 6-channel Refoss every 30s, auto-switches profiles via Tasmota relays + CGMiner API, with power-outage recovery and Supabase logging. Features a **live 3D dashboard** with real-time energy gauges, historical charts, mining fleet status, collapsible sidebars, and a password-gated remote admin panel.
- [GitHub](https://github.com/0xrphl/Solar-crypto-mining-farm-maximization-control) | [Live Dashboard](https://0xraphael.com/solar-mining-cluster)

### 3. USCIS Knowledge Base
A comprehensive RAG-ready knowledge base of **99,489 content chunks** from **4,666 USCIS pages** with OpenAI embeddings (1536-dim). Stored in PostgreSQL+pgvector, Milvus, and Neo4j. Scraped with Firecrawl, visualized with Apple's Embedding Atlas (UMAP clusters), and published on HuggingFace. One-command Docker Compose deployment with 7 services for semantic search and GraphRAG retrieval.
- [GitHub](https://github.com/0xrphl/USCIS-knowledge-base-full-website) | [HuggingFace Dataset](https://huggingface.co/datasets/0xrphl/USCIS-knowledge-base-full-website)

### 4. Media Assets Marketing AI Agent — LLM + GraphRAG + Embeddings
AI-powered LLM image asset library analyzing **420+ marketing images** with Gemini Vision AI. Builds a rich knowledge graph with LightRAG GraphRAG (13,604 entities, 22,958 relationships). Features 5-chunk-per-image ingestion pipeline, Neo4j graph storage, NanoVectorDB with 1536-dim OpenAI embeddings, 5 query modes, and a Vue.js Explorer SPA. Pre-ingested dataset on HuggingFace (~513 MB). Docker Compose deployment.
- [GitHub](https://github.com/0xrphl/Light-RAG-Marketing-Assets-Agent) | [HuggingFace Dataset](https://huggingface.co/datasets/0xrphl/Light-RAG-Marketing-Assets-Agent)

### 5. MiroFish Neo4j Fork — Multi-Agent AI Prediction Engine
A fork of MiroFish replacing Zep Cloud with local Neo4j — fully self-hosted multi-agent AI prediction engine for predictive event simulation and agentic parallel consensus. Features LLM-powered ontology generation, agent persona creation, knowledge graph building, and multi-agent debate simulation. Deployed via Docker Compose with Neo4j, ChromaDB, and Whisper ASR.
- [GitHub](https://github.com/0xrphl/mirofish-neo4j-fork)

### 6. 3D Engineering Simulations & Multi-Dataset Analytics Suites
- **Parker Solar Probe — 3D Mission & Thermodynamic Analysis Dashboard** — WebGL/R3F aerospace CFD & thermal dashboard (`8.86 R☉`, `192 km/s`, Knudsen vs. `1/r²` radiative flux, 3D spacecraft hardware & Keplerian Venus assists) | [GitHub](https://github.com/0xrphl/parker-solar-probe-mission-3D-dashboard-analysis) | [Live 3D Mission](https://0xraphael.com/college/heat-transfer-traslation-paper-3d-dashboard)
- **CFD/FEM Thermal Simulation — Fourier Heat Transfer PDE Solver** — Real-time 3D finite-difference PDE solver (`∂T/∂t = κ∇²T + q`), volumetric ray-marched rendering & KaTeX derivations | [GitHub](https://github.com/0xrphl/three-js-CFD-FEM-Thermal-Simulation-Fourier-Heat-Transfer-PDE-Solver) | [Live Simulation](https://0xraphael.com/college/heat-transfer)
- **3D Interactive Hydraulics Laboratory Simulation — Cycle 1** — 4-bench WebGL fluid mechanics digital twin (Bernoulli/Venturi, Jet Impact on Vanes, Minor Losses, Darcy-Weisbach Pipe Friction) | [GitHub](https://github.com/0xrphl/three-js-3D-Interactive-Hydraulics-machines-and-fluids-Simulation) | [Live Simulation](https://0xraphael.com/college/hydraulics-lab/cycle1/)
- **UNGRD Colombia 2025 & Multi-Dataset — SOTA 3D Analytics Nexus** — 4 synchronized 3D WebGL spatial analytics environments (UNGRD, Netflix, 540k+ Online Retail, FMCG Beverages) | [GitHub](https://github.com/0xrphl/UNGRD-Colombia-2025-Multi-Dataset-SOTA-3D-Analytics-three-js-dashboard) | [Live 3D Nexus](https://0xraphael.com/college/data-eng-ungrd)

### 7. Full-Stack Platforms, Hardware Builds & Data Automation
- **3D Agora Lab — E-commerce & Engineering Hub** — Full-stack React/Supabase/Google OAuth/Mercado Pago storefront & 3D printing/CAD/IoT engineering portal | [GitHub](https://github.com/0xrphl/agora-ecommerce) | [Visit Store](https://3dagoralab.com/store)
- **ESP32-DIV V2 — Battery Mod & Custom Case Build** — Dual-18650 Li-Ion hardware mod, custom SolidWorks 3D-printed enclosure & Rust firmware flasher | [GitHub](https://github.com/0xrphl/esp32-div-v2-battery-mod)
- **Duplicate PDF Detection Algorithm** — Pixel-map SSIM pipeline processing **22,000+ PDFs** and **300,000+ pages** monthly with benchmark suites | [GitHub](https://github.com/0xrphl/Sci-kit-image-duplicate-pdf-image-batches)
- **Household Expense Dashboard** — Real-time Python Streamlit + Plotly Sankey + Google Cloud API shared finance tracker | [GitHub](https://github.com/0xrphl/Streamlit-expenses-tracker-dashboard)
- **Data Analyst Portfolio (`0xraphael.com`)** — React + Three.js (R3F) + Tailwind CSS bilingual interactive 3D portfolio | [GitHub](https://github.com/0xrphl/Data-Analyst-Portfolio)
- **Three Stone Gold Diamond Ring** — Parametric SOLIDWORKS CAD design with SOLIDWORKS Visualize ray-traced renders | [GitHub](https://github.com/0xrphl/Three-stone-radiant-cut-diamond-ring-SOLIDWORKS-project)
- **Intake & CRM System**, **Google Calendar Events Analysis**, **Crypto Portfolio Tracker**, and **Budget & Expenses Dashboard** — Google Sheets + Apps Script + External APIs + Looker Studio BI pipelines.

## Technologies (Portfolio Stack)

- [React](https://reactjs.org/): JavaScript library for building user interfaces.
- [Three.js](https://threejs.org/) / [React-Three-Fiber](https://github.com/pmndrs/react-three-fiber): 3D rendering with interactive icosahedron technology balls and animated backgrounds.
- [Tailwind CSS](https://tailwindcss.com/): Utility-first CSS framework with glassmorphism effects.
- [Vite](https://vitejs.dev/): Fast build tool and development server.
- [Framer Motion](https://www.framer.com/motion/): Animation library for React.

## Installation

To run this portfolio locally, follow these steps:

1. **Clone this repository:**
    ```bash
    git clone https://github.com/0xrphl/Data-Analyst-Portfolio.git
    ```

2. **Navigate to the project directory:**
    ```bash
    cd Data-Analyst-Portfolio
    ```

3. **Install dependencies:**
    ```bash
    npm install
    ```

4. **Start the development server:**
    ```bash
    npm run dev
    ```

5. **Open your browser and visit:**
    ```
    http://localhost:5173
    ```
   You should now be able to view the portfolio locally.

## Usage

Explore the portfolio to discover my AI engineering and data analysis projects, view visualizations, interact with 3D technology displays, and gain insights into my skills and capabilities. Use the language toggle to switch between English and Spanish.

## Bugs & Fixes

**V3.0 — All Known Issues Resolved:**
- ✅ Mobile platform optimization complete (dynamic render quality, reduced particles)
- ✅ Heavy orb animations disabled on mobile for performance
- ✅ Tech balls grid offset fixed for mobile
- ✅ GLM-V SVG replaced with PNG for better quality
- ✅ MiroFish carousel banner ordering fixed
- ✅ Anthropic tooltip renamed to Anthropic Claude

## Contributing

If you'd like to contribute to this project, feel free to open an issue or submit a pull request. Your feedback and contributions are highly appreciated!

## License

This project is licensed under the [MIT License](LICENSE).

## Contact

Feel free to reach out to me via email at [0xrphl@gmail.com](mailto:0xrphl@gmail.com) or connect with me on [LinkedIn](https://www.linkedin.com/in/0xraphael/).

## Heat Transfer Simulation

Interactive WebGL thermal simulation accessible at `/college/heat-transfer`. Built with **React Three Fiber**, it solves the **general Fourier heat transfer PDE** (∂T/∂t = κ∇²T + q) in real-time on a 3D finite-difference grid (up to 40³). Two simulation modes:

- **🧱 Solid Cube** — insulating material with an embedded volumetric heater, Dirichlet boundary conditions on all faces.
- **🔥 Furnace (Hollow Cube)** — configurable shell material and cavity fill (still air, convection, radiation, argon, vacuum), with an interior heater and energy balance tracking.

Features volumetric ray-marched rendering with clip planes, contour bands, color-mapped temperature fields, a full LaTeX-rendered PDE derivation panel (KaTeX), and Leva GUI controls for material properties, grid resolution, and visualization parameters. Converges to analytical steady-state with energy balance validation (q_in = q_out).

**Tech:** React Three Fiber · Three.js · WebGL · Vite · KaTeX · Leva · Web Workers · JavaScript

## Version History

- **V3.5** (December 2026) — Current version
  - Reordered all 19 portfolio project cards by technical complexity & engineering impact: **Electric Delta-Kart IoT Telemetry (`LilyGO T-SIM7672G 4G LTE + 3D R3F Dashboard`)** #1 and **Solar Crypto Mining Farm (`Autonomous Surplus Maximization Control`)** #2, followed by AI/GraphRAG systems, 3D WebGL CFD/physics simulations, full-stack platforms, hardware mods, and BI automation pipelines.
  - Added **Recruiter Category Filter Pills** on the Projects section (*All Projects, IoT & Embedded Systems, AI/Agents & RAG, Mechanical Eng./CAD & CFD, Full-Stack & 3D WebGL, Databases/Vector & Cloud, Data Science/BI & Analytics, Automation & Scripting*) with live project counts and EN/ES localization matching the 3D technology balls palette.
  - Upgraded Project Cards with a **fluid any-screen-width CSS Grid** (`320px+` mobile, tablet, laptop, and ultra-wide desktop), touch-swipeable carousels with `1 / N` slide badges & compact dots, and expandable descriptions.
  - Synced latest **Electric Delta-Kart IoT Telemetry** build (`1x–1000x` GPS replay, 2× remote ESP-NOW ESP32 DevKit nodes, Rodrigues 3D gravity decomposition, full circuit schematic + 3 live dashboard screenshots first in carousel).

- **V3.4** (November 2026)
  - Upgraded **Electric Delta-Kart IoT Telemetry (`LilyGO T-SIM7672G V1.1 ESP32-S3`)** with Quad-I2C + 1-Wire instrumentation: **TI INA226 / INA228 48V DC Traction Pack Monitor** (`GPIO 6 SDA / GPIO 7 SCL`, `V/A/W/Wh`), **Red 4-Pin Sensirion SHT31-DIS** (`GPIO 40/39`, `0x44` + CRC-8 + Magnus dew point), **Waterproof M12 DS18B20 1-Wire Probe(s)** (`GPIO 15` + `4.7kΩ` pull-up), **SIM7670G/7672G Multi-GNSS** active 28dBi LNA + UTP Pereira lock, **6-Sensor NVS/SD Calibration Suite**, **10-Subsystem Boot BIST**, concurrent `Kart-Cal-Lab` (`http://192.168.4.1/`) 30 Hz 3D Cube & Live Temp/Humidity oscilloscope dashboard, 8 downloadable datasheets, updated `1780×1130` `circuit_layout_full.{svg,png}`, and 16-image portfolio carousel.

- **V3.3** (August 2026)
  - Added **CFD/FEM Thermal Simulation — Fourier Heat Transfer PDE Solver** at `/college/heat-transfer`
  - Interactive WebGL simulation solving the Fourier heat equation (∂T/∂t = κ∇²T + q) with React Three Fiber
  - Two modes: solid insulating cube and hollow furnace with configurable materials
  - Volumetric rendering, clip planes, contour bands, KaTeX derivation panel, Leva GUI controls
  - 2-image carousel project card (first position) with live demo + GitHub buttons
  - Full Spanish translations for project card
  - Added `katex` and `leva` dependencies to main portfolio

- **V3.2** (July 2025)
  - Added **ESP32-DIV V2 — Battery Mod & Custom Case Build** project card with 11-image carousel (front isometric, front closeup, SolidWorks isometric, assembled photos, CAD views, flasher screenshot)
  - Full English/Spanish descriptions and tags (ESP32-S3, IoT, Arduino, C/C++, SolidWorks, 3D Printing, Hardware Mod, 18650 Battery, Wireless Security, Rust Flasher, Open Source)
  - GitHub link: [esp32-div-v2-battery-mod](https://github.com/0xrphl/esp32-div-v2-battery-mod)
  - Reordered projects: ESP32-DIV V2 first, Solar Mining second, then remaining projects

- **V3.1** (July 2025)
  - **Solar Mining Cluster Live Dashboard** — Full-screen Three.js 3D scene with animated house, solar panels, miners, sun, wires, pets, and environment. Collapsible left/right sidebars with live energy gauges, phase breakdowns, channel details, energy saved metrics, historical charts, mining fleet status (4 miners with on/off indicators), 16 mining profiles, profile usage charts, AntPool integration, transitions timeline, and password-gated admin panel. Mobile landscape prompt. Supabase real-time data with v4 schema (30+ columns, per-phase/per-channel granularity).
  - Added `solarDashboardFull` and `solarDashboardZoom` screenshots as first carousel images
  - Shortened solar project description for readability
  - Sleek thin scrollbar styling for dashboard sidebars
  - Dark gray borders (`border-gray-800`) replacing white borders on all sidebar cards
  - Navbar title with fade-in animation (two-row stacked layout)
  - Mobile portrait rotate prompt for dashboard

- **V3.0** (July 2025)
  - Added USCIS Knowledge Base project with repo cover image carousel
  - Added Media Assets Marketing AI Agent project (LightRAG GraphRAG + Gemini Vision)
  - HuggingFace SVG logo integration in project cards
  - Updated project ordering (USCIS first, Media Agent second)

- **V2.9** (June 2025)
  - Added USCIS Knowledge Base project card with 7-image carousel + GitHub/HuggingFace dual buttons
  - Added MiroFish Neo4j Fork project card with 9-image carousel
  - Added MiroFish tag + predictive markets/agentic consensus descriptions
  - Banner-first carousel ordering + 6s auto-advance

- **V2.8** (2025)
  - Added Duplicate PDF Detection Algorithm project card with benchmark chart carousel
  - Added synthetic comparison composites (exact match + non-match)
  - Added Household Expense Dashboard project card with image carousel
  - Added LM Studio, ComfyUI, and GLM-V OCR to technologies

- **V2.7** (2025)
  - Dark orb card animations on About service cards and Works project cards
  - Animated gradient backgrounds and glassmorphism on Feedbacks section
  - Stars background in hero section, glassmorphism on contact card
  - Mobile performance optimization (disabled heavy orb animations)

- **V2.6** (2025)
  - Split Engineering into Mechanical Eng. and IoT & Embedded Systems categories
  - Added Arduino, ESP32 (Espressif), Microchip PIC, Selenium
  - Tech balls grid layout improvements and FOV adjustments for filtered categories

- **V2.5** (2025)
  - Added 30+ new technology icons with category-based filtering
  - 3D icosahedron surfaces with category colors and improved lighting
  - Added Technologies and Projects nav links
  - Added MiroFish to AI & ML category
  - Responsive layout improvements, hamburger nav at lg breakpoint
  - Removed dist, .vs, .vscode from tracking

- **V1.2** (February 2024)
  - Added Spanish language support
  - Fixed mobile rendering and navigation issues
  - Optimized resource consumption for mobile devices

- **V1.1** (April 2024)
  - Previous stable version

- **V0.54** (January 2024)
  - Initial release with mobile navigation issues
