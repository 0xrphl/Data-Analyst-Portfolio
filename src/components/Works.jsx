import React, { useEffect, useState, useCallback, useRef, useMemo, memo } from "react";
import { motion } from "framer-motion";
import { Link } from "react-router-dom";
import { styles } from "../styles";
import { github, HuggingFace } from "../assets";
import { SectionWrapper } from "../hoc";
import { projects, PROJECT_CATEGORIES } from "../constants";
import { fadeIn, textVariant } from "../utils/motion";
import { useLanguage } from "../context/LanguageContext";

// Lightweight Touch-Friendly Carousel: renders ONLY the active slide (lazy decoded), supports swipe & pauses off-screen
const ImageCarousel = memo(({ images, name }) => {
  const [current, setCurrent] = useState(0);
  const [inView, setInView] = useState(false);
  const containerRef = useRef(null);
  const touchStartX = useRef(null);
  const touchStartY = useRef(null);
  const total = images.length;

  useEffect(() => {
    setCurrent(0);
  }, [images]);

  useEffect(() => {
    const el = containerRef.current;
    if (!el || typeof IntersectionObserver === "undefined") {
      setInView(true);
      return;
    }
    const obs = new IntersectionObserver(
      ([entry]) => setInView(entry.isIntersecting),
      { rootMargin: "120px" }
    );
    obs.observe(el);
    return () => obs.disconnect();
  }, []);

  useEffect(() => {
    if (!inView || total <= 1) return;
    const timer = setInterval(() => {
      setCurrent((prev) => (prev + 1) % total);
    }, 6000);
    return () => clearInterval(timer);
  }, [inView, total]);

  const goTo = useCallback((idx) => setCurrent(idx), []);
  const prev = useCallback((e) => {
    if (e) e.stopPropagation();
    setCurrent((p) => (p - 1 + total) % total);
  }, [total]);
  const next = useCallback((e) => {
    if (e) e.stopPropagation();
    setCurrent((p) => (p + 1) % total);
  }, [total]);

  const handleTouchStart = useCallback((e) => {
    if (!e.touches || e.touches.length === 0) return;
    touchStartX.current = e.touches[0].clientX;
    touchStartY.current = e.touches[0].clientY;
  }, []);

  const handleTouchEnd = useCallback((e) => {
    if (touchStartX.current === null || !e.changedTouches || e.changedTouches.length === 0) return;
    const dx = e.changedTouches[0].clientX - touchStartX.current;
    const dy = e.changedTouches[0].clientY - (touchStartY.current ?? 0);
    touchStartX.current = null;
    touchStartY.current = null;
    if (Math.abs(dx) > 36 && Math.abs(dx) > Math.abs(dy)) {
      if (dx < 0) {
        setCurrent((p) => (p + 1) % total);
      } else {
        setCurrent((p) => (p - 1 + total) % total);
      }
    }
  }, [total]);

  const isCompactDots = total > 8;

  return (
    <div
      ref={containerRef}
      onTouchStart={handleTouchStart}
      onTouchEnd={handleTouchEnd}
      className="carousel-container relative w-full h-full overflow-hidden rounded-2xl select-none"
    >
      <img
        key={`${name}-slide-${current}`}
        src={images[current]}
        alt={`${name} screenshot ${current + 1}`}
        loading="lazy"
        decoding="async"
        className="w-full h-full object-cover rounded-2xl transition-opacity duration-300"
      />

      {total > 1 && (
        <div
          className="absolute top-2.5 left-2.5 z-10 px-2 py-0.5 rounded-full text-[10px] sm:text-[11px] font-semibold text-white/90 pointer-events-none"
          style={{
            background: "rgba(0, 0, 0, 0.55)",
            backdropFilter: "blur(4px)",
            WebkitBackdropFilter: "blur(4px)",
            border: "1px solid rgba(255,255,255,0.14)",
          }}
        >
          {current + 1} / {total}
        </div>
      )}

      {total > 1 && (
        <>
          <button onClick={prev} className="carousel-arrow carousel-arrow-left" aria-label="Previous image">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2.5" strokeLinecap="round" strokeLinejoin="round">
              <polyline points="15 18 9 12 15 6" />
            </svg>
          </button>

          <button onClick={next} className="carousel-arrow carousel-arrow-right" aria-label="Next image">
            <svg width="16" height="16" viewBox="0 0 24 24" fill="none" stroke="currentColor" strokeWidth="2.5" strokeLinecap="round" strokeLinejoin="round">
              <polyline points="9 18 15 12 9 6" />
            </svg>
          </button>

          <div className={`carousel-dots ${isCompactDots ? "carousel-dots-compact" : ""}`}>
            {images.map((_, i) => (
              <button
                key={`dot-${i}`}
                onClick={(e) => {
                  e.stopPropagation();
                  goTo(i);
                }}
                className={`carousel-dot ${i === current ? "carousel-dot-active" : ""}`}
                aria-label={`Go to slide ${i + 1}`}
              />
            ))}
          </div>
        </>
      )}
    </div>
  );
});

const ProjectCard = memo(({
  index,
  name,
  description,
  tags,
  image,
  source_code_link,
  huggingface_link,
  live_demo_link,
  live_demo_label,
  live_demo_style,
  className,
  readMoreLabel,
  showLessLabel,
}) => {
  const isCarousel = Array.isArray(image);
  const [expanded, setExpanded] = useState(false);
  const isLongDescription = description && description.length > 230;

  return (
    <motion.div
      initial={{ opacity: 0, y: 20 }}
      animate={{ opacity: 1, y: 0 }}
      transition={{ duration: 0.3, delay: Math.min(index * 0.035, 0.22), ease: "easeOut" }}
      className="w-full min-w-0 h-full"
    >
      <div
        className={`works-card p-3.5 sm:p-5 rounded-2xl h-full border border-white/[0.07] hover:border-white/[0.16] transition-all duration-200 hover:-translate-y-1 ${className || ""}`}
        style={{ contain: "layout style paint" }}
      >
        <div className="works-card-bg" />

        <div className="works-card-content flex flex-col h-full min-w-0">
          <div className="relative w-full aspect-[16/10] sm:aspect-auto sm:h-[220px] flex-shrink-0">
            {isCarousel ? (
              <ImageCarousel images={image} name={name} />
            ) : (
              <img
                src={image}
                alt={name}
                loading="lazy"
                decoding="async"
                className="w-full h-full object-cover rounded-2xl"
              />
            )}

            <div className="absolute top-2.5 right-2.5 flex justify-end card-img_hover gap-2 z-10" style={{ pointerEvents: "none" }}>
              {huggingface_link && (
                <button
                  type="button"
                  onClick={() => window.open(huggingface_link, "_blank", "noopener,noreferrer")}
                  className="w-9 h-9 sm:w-10 sm:h-10 rounded-full flex justify-center items-center cursor-pointer shadow-md transition-transform hover:scale-105 active:scale-95"
                  style={{ pointerEvents: "auto", background: "linear-gradient(135deg, #FFD21E 0%, #FFB800 100%)" }}
                  aria-label={`${name} HuggingFace dataset`}
                >
                  <img src={HuggingFace} alt="huggingface dataset" loading="lazy" className="w-3/4 h-3/4 object-contain" />
                </button>
              )}
              {source_code_link && (
                <button
                  type="button"
                  onClick={() => window.open(source_code_link, "_blank", "noopener,noreferrer")}
                  className="black-gradient w-9 h-9 sm:w-10 sm:h-10 rounded-full flex justify-center items-center cursor-pointer shadow-md border border-white/15 transition-transform hover:scale-105 active:scale-95"
                  style={{ pointerEvents: "auto" }}
                  aria-label={`${name} GitHub repository`}
                >
                  <img src={github} alt="source code" loading="lazy" className="w-1/2 h-1/2 object-contain" />
                </button>
              )}
            </div>
          </div>

          <div className="mt-3.5 sm:mt-5 flex-1 flex flex-col min-w-0">
            <h3 className="text-white font-bold text-[18px] xs:text-[20px] sm:text-[22px] leading-snug break-words">
              {name}
            </h3>
            <p
              className={`mt-2 text-secondary text-[13px] sm:text-[14px] leading-[21px] sm:leading-[22px] break-words ${
                !expanded && isLongDescription ? "line-clamp-4" : ""
              }`}
            >
              {description}
            </p>
            {isLongDescription && (
              <button
                type="button"
                onClick={() => setExpanded((prev) => !prev)}
                className="mt-1.5 self-start text-[12px] font-semibold text-[#58a6ff] hover:text-[#79c0ff] transition-colors cursor-pointer"
              >
                {expanded ? `▲ ${showLessLabel}` : `▼ ${readMoreLabel}`}
              </button>
            )}
          </div>

          <div className="mt-auto pt-3">
            {live_demo_link && (
              live_demo_link.startsWith("http") ? (
                <a
                  href={live_demo_link}
                  target="_blank"
                  rel="noopener noreferrer"
                  className="mb-3 inline-flex items-center justify-center gap-2 w-full py-2.5 px-3 rounded-xl font-semibold text-[13px] sm:text-[14px] text-white text-center transition-transform duration-200 hover:scale-[1.02] active:scale-[0.98]"
                  style={live_demo_style || { background: "linear-gradient(90deg, #FFA500 0%, #FF7A00 50%, #FFD700 100%)" }}
                >
                  {live_demo_label || "⚡ Live 3D Dashboard"}
                </a>
              ) : (
                <Link
                  to={live_demo_link}
                  className="mb-3 inline-flex items-center justify-center gap-2 w-full py-2.5 px-3 rounded-xl font-semibold text-[13px] sm:text-[14px] text-white text-center transition-transform duration-200 hover:scale-[1.02] active:scale-[0.98]"
                  style={live_demo_style || { background: "linear-gradient(90deg, #FFA500 0%, #FF7A00 50%, #FFD700 100%)" }}
                >
                  {live_demo_label || "⚡ Live 3D Dashboard"}
                </Link>
              )
            )}

            <div className="flex flex-wrap gap-x-2 gap-y-1">
              {tags.map((tag) => (
                <p key={`${name}-${tag.name}`} className={`text-[11.5px] sm:text-[13px] font-medium ${tag.color}`}>
                  #{tag.name}
                </p>
              ))}
            </div>
          </div>
        </div>
      </div>
    </motion.div>
  );
});


const Works = () => {
  const { currentLanguage, t } = useLanguage();
  const [activeCategory, setActiveCategory] = useState("All");

  const allProjects = projects[currentLanguage] || projects.en;
  const categoryLabels = t("projectCategories") || {};
  const categoryKeys = Object.keys(PROJECT_CATEGORIES);

  const filteredProjects = useMemo(() => {
    if (activeCategory === "All") return allProjects;
    return allProjects.filter(
      (project) => Array.isArray(project.categories) && project.categories.includes(activeCategory)
    );
  }, [allProjects, activeCategory]);

  const getCategoryCount = useCallback(
    (catKey) => {
      if (catKey === "All") return allProjects.length;
      return allProjects.filter(
        (project) => Array.isArray(project.categories) && project.categories.includes(catKey)
      ).length;
    },
    [allProjects]
  );

  const readMoreLabel = t("readMore") || "Read more";
  const showLessLabel = t("showLess") || "Show less";

  return (
    <div className="relative w-full mx-auto min-w-0">
      <motion.div variants={textVariant()}>
        <p className={`${styles.sectionSubText} text-[14px] sm:text-[18px]`}>{t("myWork")}</p>
        <h2 className={`${styles.sectionHeadText} text-[30px] sm:text-[50px]`}>{t("projects")}</h2>
      </motion.div>

      <div className="w-full flex flex-col">
        <motion.p
          variants={fadeIn("", "", 0.05, 0.4)}
          className="mt-3 text-secondary text-[14px] sm:text-[17px] max-w-3xl leading-[24px] sm:leading-[30px]"
        >
          {t("projectsDescription")}
        </motion.p>
      </div>

      {/* Category Filter Pills — matches 3D Tech Balls palette, touch-scrollable on mobile & wrapped on desktop */}
      <div className="mt-6 sm:mt-8 w-full">
        <div className="projects-category-scroll flex sm:flex-wrap sm:justify-center gap-2 sm:gap-2.5 pb-2 sm:pb-0">
          {categoryKeys.map((catKey) => {
            const cat = PROJECT_CATEGORIES[catKey];
            const isActive = activeCategory === catKey;
            const count = getCategoryCount(catKey);
            const label = categoryLabels[catKey] || cat.label;

            return (
              <button
                key={catKey}
                type="button"
                onClick={() => setActiveCategory(catKey)}
                className={`
                  flex-shrink-0 px-3 sm:px-3.5 py-1.5 rounded-full text-xs sm:text-sm font-medium
                  transition-all duration-300 ease-in-out cursor-pointer
                  border-2 whitespace-nowrap
                  ${
                    isActive
                      ? "text-white shadow-lg sm:scale-105"
                      : "text-gray-300 border-gray-600 hover:border-gray-400 hover:text-white bg-transparent"
                  }
                `}
                style={
                  isActive
                    ? {
                        backgroundColor: cat.color,
                        borderColor: cat.color,
                        boxShadow: `0 0 15px ${cat.color}55`,
                      }
                    : {}
                }
              >
                {label} ({count})
              </button>
            );
          })}
        </div>

        {activeCategory !== "All" && (
          <div className="mt-3 flex items-center justify-between sm:justify-center gap-3 text-xs sm:text-sm text-secondary px-1">
            <span>
              {t("showingProjects") || "Showing"}{" "}
              <strong className="text-white">{filteredProjects.length}</strong>{" "}
              {t("ofProjects") || "of"} {allProjects.length}{" "}
              {t("projectsLabel") || "projects"}
            </span>
            <button
              type="button"
              onClick={() => setActiveCategory("All")}
              className="px-2.5 py-0.5 rounded-full text-xs font-medium text-white/90 bg-white/10 hover:bg-white/20 border border-white/15 transition-colors cursor-pointer"
            >
              ✕ {categoryLabels["All"] || "All"}
            </button>
          </div>
        )}
      </div>

      {/* Responsive Any-Width Project Cards Grid */}
      <div className="projects-grid mt-7 sm:mt-12 w-full">
        {filteredProjects.map((project, index) => (
          <ProjectCard
            key={`${activeCategory}-${project.name}`}
            index={index}
            readMoreLabel={readMoreLabel}
            showLessLabel={showLessLabel}
            {...project}
          />
        ))}
      </div>
    </div>
  );
};

export default SectionWrapper(Works, "projects");
