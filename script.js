document.addEventListener('DOMContentLoaded', () => {
  const navToggleButton = document.querySelector('.nav-toggle');
  const navLinks = document.getElementById('primary-navigation');

  if (navToggleButton && navLinks) {
    navToggleButton.addEventListener('click', () => {
      const isOpen = navToggleButton.getAttribute('aria-expanded') === 'true';
      navToggleButton.setAttribute('aria-expanded', String(!isOpen));
      navLinks.setAttribute('data-visible', String(!isOpen));
    });
  }

  // Close mobile nav on link click
  document.querySelectorAll('#primary-navigation a[href^="#"]').forEach((link) => {
    link.addEventListener('click', () => {
      if (navToggleButton && navLinks) {
        navToggleButton.setAttribute('aria-expanded', 'false');
        navLinks.setAttribute('data-visible', 'false');
      }
    });
  });

  // Smooth scroll offset for sticky header
  document.querySelectorAll('a[href^="#"]').forEach((anchor) => {
    anchor.addEventListener('click', (e) => {
      const href = anchor.getAttribute('href') || '';
      const targetId = href.startsWith('#') ? href.slice(1) : '';
      const target = targetId ? document.getElementById(targetId) : null;
      if (target) {
        e.preventDefault();
        const header = document.querySelector('.site-header');
        const headerHeight = header ? header.getBoundingClientRect().height : 0;
        const top = target.getBoundingClientRect().top + window.pageYOffset - (headerHeight + 8);
        window.scrollTo({ top, behavior: 'smooth' });
      }
    });
  });

  // Contact form handler
  const form = document.getElementById('quote-form');
  const status = document.getElementById('form-status');
  if (form) {
    form.addEventListener('submit', (event) => {
      event.preventDefault();

      // Honeypot
      const honeypot = form.querySelector('input[name="company"]');
      if (honeypot && honeypot.value) {
        return; // silently drop bots
      }

      // Basic validation
      if (!form.reportValidity()) {
        if (status) {
          status.textContent = 'Please fix the highlighted fields.';
          status.className = 'form-status error';
        }
        return;
      }

      const formData = new FormData(form);
      const fullName = String(formData.get('fullName') || '').trim();
      const email = String(formData.get('email') || '').trim();
      const phone = String(formData.get('phone') || '').trim();
      const eventDate = String(formData.get('eventDate') || '').trim();
      const guests = String(formData.get('guests') || '').trim();
      const budget = String(formData.get('budget') || '').trim();
      const message = String(formData.get('message') || '').trim();

      const subject = encodeURIComponent(`Catering Inquiry: ${eventDate || 'New'} • ${guests || '?'} guests`);
      const bodyLines = [
        `Name: ${fullName}`,
        `Email: ${email}`,
        phone ? `Phone: ${phone}` : null,
        `Event Date: ${eventDate}`,
        `Guests: ${guests}`,
        `Budget: ${budget}`,
        '',
        'Event details:',
        message,
      ].filter(Boolean);

      const body = encodeURIComponent(bodyLines.join('\n'));
      const mailto = `mailto:hello@yourcatering.com?subject=${subject}&body=${body}`;

      // Attempt to open the user's mail client
      window.location.href = mailto;
      if (status) {
        status.textContent = 'Opening your email client... If it does not open, email us directly.';
        status.className = 'form-status success';
      }

      // Optional: reset form after a short delay
      setTimeout(() => form.reset(), 400);
    });
  }
});