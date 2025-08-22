// Mouse tracking and interactions
let mousePosition = { x: 0, y: 0 }
let lastMousePosition = { x: 0, y: 0 }
let mouseVelocity = { x: 0, y: 0 }
let isMouseMoving = false
let hoveredElement = null
let mouseTrail = []
let mouseTimeout

// Custom cursor element
const cursor = document.getElementById("custom-cursor")
const trailContainer = document.getElementById("mouse-trail")

// Floating background elements
const floatingBg1 = document.getElementById("floating-bg-1")
const floatingBg2 = document.getElementById("floating-bg-2")
const floatingBg3 = document.getElementById("floating-bg-3")

// Initialize Lucide icons
const lucide = window.lucide // Declare the lucide variable
document.addEventListener("DOMContentLoaded", () => {
  lucide.createIcons()

  // Mobile menu toggle
  const mobileToggle = document.getElementById("mobile-toggle")
  const navMenu = document.getElementById("nav-menu")

  mobileToggle.addEventListener("click", () => {
    navMenu.classList.toggle("active")
  })

  // Close mobile menu when clicking nav links
  const navLinks = document.querySelectorAll(".nav-link")
  navLinks.forEach((link) => {
    link.addEventListener("click", () => {
      navMenu.classList.remove("active")
    })
  })
})

// Mouse move handler
document.addEventListener("mousemove", (e) => {
  const newPosition = { x: e.clientX, y: e.clientY }

  // Calculate velocity
  mouseVelocity = {
    x: newPosition.x - lastMousePosition.x,
    y: newPosition.y - lastMousePosition.y,
  }

  mousePosition = newPosition
  lastMousePosition = newPosition
  isMouseMoving = true

  // Update cursor position
  updateCursor()

  // Add trail point
  addTrailPoint(newPosition)

  // Update floating backgrounds
  updateFloatingBackgrounds()

  // Clear moving state after 100ms
  clearTimeout(mouseTimeout)
  mouseTimeout = setTimeout(() => {
    isMouseMoving = false
    updateCursor()
  }, 100)
})

// Mouse leave handler
document.addEventListener("mouseleave", () => {
  isMouseMoving = false
  clearTrail()
  updateCursor()
})

// Update cursor appearance and position
function updateCursor() {
  if (!cursor) return

  const scale = isMouseMoving ? (hoveredElement ? 1.2 : 1) : 1
  const opacity = isMouseMoving ? (hoveredElement ? 0.9 : 0.6) : 0.3

  let size = 24
  let offsetX = 12
  let offsetY = 12

  // Reset cursor classes
  cursor.className = ""

  if (hoveredElement) {
    if (hoveredElement.includes("button")) {
      cursor.classList.add("button")
      size = 48
      offsetX = 24
      offsetY = 24
    } else if (hoveredElement.includes("card")) {
      cursor.classList.add("card")
      size = 48
      offsetX = 24
      offsetY = 24
    } else if (hoveredElement.includes("nav")) {
      cursor.classList.add("nav")
      size = 32
      offsetX = 16
      offsetY = 16
    } else if (hoveredElement.includes("skill") || hoveredElement.includes("tag")) {
      cursor.classList.add("skill")
      size = 32
      offsetX = 16
      offsetY = 16
    }
    cursor.classList.add("hovering")
  }

  cursor.style.left = mousePosition.x - offsetX + "px"
  cursor.style.top = mousePosition.y - offsetY + "px"
  cursor.style.transform = `scale(${scale}) rotate(${mouseVelocity.x * 0.5}deg)`
  cursor.style.opacity = opacity
}

// Add trail point
function addTrailPoint(position) {
  const trailPoint = document.createElement("div")
  trailPoint.className = "trail-point"
  trailPoint.style.left = position.x - 6 + "px"
  trailPoint.style.top = position.y - 6 + "px"

  trailContainer.appendChild(trailPoint)

  mouseTrail.push(trailPoint)

  // Keep only last 8 trail points
  if (mouseTrail.length > 8) {
    const oldPoint = mouseTrail.shift()
    if (oldPoint && oldPoint.parentNode) {
      oldPoint.parentNode.removeChild(oldPoint)
    }
  }

  // Update trail point opacities
  mouseTrail.forEach((point, index) => {
    const opacity = ((index + 1) / mouseTrail.length) * 0.5
    const scale = (index + 1) / mouseTrail.length
    point.style.opacity = opacity
    point.style.transform = `scale(${scale}) rotate(45deg)`
  })
}

// Clear trail
function clearTrail() {
  mouseTrail.forEach((point) => {
    if (point && point.parentNode) {
      point.parentNode.removeChild(point)
    }
  })
  mouseTrail = []
}

// Update floating backgrounds
function updateFloatingBackgrounds() {
  if (floatingBg1) {
    const x = mousePosition.x * 0.1 - 192 + Math.sin(mousePosition.y * 0.01) * 20
    const y = mousePosition.y * 0.1 - 192 + Math.cos(mousePosition.x * 0.01) * 20
    const scale = 1 + (isMouseMoving ? 0.1 : 0)

    floatingBg1.style.left = x + "px"
    floatingBg1.style.top = y + "px"
    floatingBg1.style.transform = `scale(${scale})`
  }

  if (floatingBg2) {
    const x = window.innerWidth - mousePosition.x * 0.05 - 144
    const y = window.innerHeight - mousePosition.y * 0.05 - 144
    const scale = 1 + (hoveredElement ? 0.15 : 0)
    const rotation = mouseVelocity.x * 0.1

    floatingBg2.style.right = window.innerWidth - x + "px"
    floatingBg2.style.bottom = window.innerHeight - y + "px"
    floatingBg2.style.transform = `scale(${scale}) rotate(${rotation}deg)`
  }

  if (floatingBg3) {
    const x = mousePosition.x * 0.15 + 100
    const y = mousePosition.y * 0.15 + 100
    const opacity = isMouseMoving ? 0.6 : 0.3

    floatingBg3.style.left = x + "px"
    floatingBg3.style.top = y + "px"
    floatingBg3.style.opacity = opacity
  }
}

// Handle hover events
function handleMouseEnter(elementType) {
  hoveredElement = elementType
  updateCursor()
}

function handleMouseLeave() {
  hoveredElement = null
  updateCursor()
}

// Add hover event listeners to all interactive elements
document.addEventListener("DOMContentLoaded", () => {
  // Add hover listeners to elements with data-element attributes
  const interactiveElements = document.querySelectorAll("[data-element]")

  interactiveElements.forEach((element) => {
    const elementType = element.getAttribute("data-element")

    element.addEventListener("mouseenter", () => handleMouseEnter(elementType))
    element.addEventListener("mouseleave", handleMouseLeave)
  })
})

// Smooth scrolling function
function scrollToSection(sectionId) {
  const element = document.getElementById(sectionId)
  if (element) {
    element.scrollIntoView({
      behavior: "smooth",
      block: "start",
    })

    // Add shake effect to cursor
    hoveredElement = `scroll-${sectionId}`
    setTimeout(() => {
      hoveredElement = null
      updateCursor()
    }, 300)
  }
}

// Add scroll event listener for nav link active states
window.addEventListener("scroll", () => {
  const sections = ["about", "experience", "portfolio", "contact"]
  const navLinks = document.querySelectorAll(".nav-link")

  let currentSection = ""

  sections.forEach((sectionId) => {
    const section = document.getElementById(sectionId)
    if (section) {
      const rect = section.getBoundingClientRect()
      if (rect.top <= 100 && rect.bottom >= 100) {
        currentSection = sectionId
      }
    }
  })

  navLinks.forEach((link) => {
    link.classList.remove("active")
    if (link.getAttribute("href") === `#${currentSection}`) {
      link.classList.add("active")
    }
  })
})

// Add click handlers for buttons and links
document.addEventListener("DOMContentLoaded", () => {
  // Portfolio button
  const portfolioButtons = document.querySelectorAll('[onclick*="portfolio"]')
  portfolioButtons.forEach((button) => {
    button.addEventListener("click", () => scrollToSection("portfolio"))
  })

  // Contact buttons
  const contactButtons = document.querySelectorAll('[onclick*="contact"]')
  contactButtons.forEach((button) => {
    button.addEventListener("click", () => scrollToSection("contact"))
  })

  // Nav links
  const navLinks = document.querySelectorAll(".nav-link")
  navLinks.forEach((link) => {
    link.addEventListener("click", function (e) {
      e.preventDefault()
      const sectionId = this.getAttribute("href").substring(1)
      scrollToSection(sectionId)
    })
  })
})

// Intersection Observer for animations
const observerOptions = {
  threshold: 0.1,
  rootMargin: "0px 0px -50px 0px",
}

const observer = new IntersectionObserver((entries) => {
  entries.forEach((entry) => {
    if (entry.isIntersecting) {
      entry.target.style.opacity = "1"
      entry.target.style.transform = "translateY(0)"
    }
  })
}, observerOptions)

// Observe cards and sections for scroll animations
document.addEventListener("DOMContentLoaded", () => {
  const animatedElements = document.querySelectorAll(".card, .section-header")

  animatedElements.forEach((element) => {
    element.style.opacity = "0"
    element.style.transform = "translateY(20px)"
    element.style.transition = "opacity 0.6s ease, transform 0.6s ease"
    observer.observe(element)
  })
})
