import { milestoneCardTemplate, actionButtonTemplate } from "./templates.js";

/**
 * Renders a list of milestones inside a container.
 *
 * @param {Object} params
 * @param {HTMLElement} params.container - The DOM container to render milestones into
 * @param {Array} params.milestones - Array of milestone objects
 * @param {Function} params.onOpen - Callback when milestone is opened
 * @param {Function} params.onEdit - Callback when milestone is edited
 * @param {Function} params.onDelete - Callback when milestone is deleted
 */
export const renderMilestones = ({ container, milestones, onOpen, onEdit, onDelete }) => {
  const fragment = document.createDocumentFragment();

  milestones.forEach((milestone) => {
    const card = milestoneCardTemplate();

    // Set title
    const titleEl = card.querySelector('[data-role="title"]');
    titleEl.textContent = `${milestone.name} (${milestone.id})`;
    titleEl.addEventListener("click", (evt) => {
      evt.stopPropagation(); // prevent card click
      onOpen && onOpen(milestone);
    });

    // Set description
    card.querySelector('[data-field="description"]').textContent = milestone.description || "";

    // Set schedule
    card.querySelector('[data-field="startDate"]').textContent = milestone.startDate || "";
    card.querySelector('[data-field="endDate"]').textContent = milestone.endDate || "";

    // Set issues count
    card.querySelector('[data-field="issuesCount"]').textContent =
      milestone.issues ? `Issues: ${milestone.issues.length}` : "Issues: 0";

    // Actions
    const actionsWrap = card.querySelector('[data-role="actions"]');

    const editBtn = actionButtonTemplate("Edit", "edit");
    editBtn.addEventListener("click", (evt) => {
      evt.stopPropagation();
      onEdit && onEdit(milestone);
    });
    actionsWrap.appendChild(editBtn);

    const deleteBtn = actionButtonTemplate("Delete", "delete");
    deleteBtn.addEventListener("click", (evt) => {
      evt.stopPropagation();
      onDelete && onDelete(milestone);
    });
    actionsWrap.appendChild(deleteBtn);

    // Open detail when clicking anywhere on the card except buttons
    card.addEventListener("click", (evt) => {
      if (evt.target.closest("button")) return; // ignore any button clicks
      onOpen && onOpen(milestone);
    });

    fragment.appendChild(card);
  });

  container.replaceChildren(fragment);
};
