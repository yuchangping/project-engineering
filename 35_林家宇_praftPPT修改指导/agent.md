# Agent Rules

## Project Nature

This workspace is for revising an academic poster PowerPoint about machine learning in healthcare. Treat it as a document/design project, not as a software application unless scripts are explicitly added later.

## Stable Deliverables

- Preserve the original draft file.
- Produce revised PowerPoint files as separate versions.
- When possible, export final deliverables as PPTX, PDF, and a preview image.
- Keep planning and architecture notes in Markdown.

## Source Materials

- Use local files in the workspace as the primary source of truth.
- Inspect PPTX files as Office Open XML packages when needed.
- Extract slide text, image references, page dimensions, and media metadata before making structural decisions.
- Do not overwrite source files unless the user explicitly asks for that.

## Technology And Tools

- Primary format: Microsoft PowerPoint `.pptx`.
- Supporting formats: `.pdf`, `.png`, `.jpg`, `.md`.
- Useful inspection tools: PowerShell, Python, ZIP/XML parsing, Pillow for image metadata.
- Use bundled workspace runtimes when available.
- Prefer reproducible scripts for repeated extraction, validation, export, or asset checks.
- GPT Image 2 generation should use the project prompt files under `gptimage2_poster_task/prompts/` when available.
- Do not expose API keys, tokens, or provider base URLs in chat, manifests, screenshots, or reports.

## Content Principles

- The final poster should communicate benefits, risks, and trust issues of machine learning in healthcare.
- Organize content around background, applications, challenges, conclusion, and references.
- Keep English concise, academic, and presentation-friendly.
- Remove duplicated content before visual redesign.
- Keep references tied to data, images, or claims used in the poster.

## Design Principles

- Favor a dense but readable academic poster layout.
- Use clear hierarchy: title, section headings, body text, notes, references.
- Use a consistent grid, alignment system, color palette, and typography.
- Use images, diagrams, icons, and data callouts only when they support comprehension.
- Avoid large empty zones, arbitrary decoration, inconsistent fonts, and stretched images.
- Maintain enough spacing for readability; do not solve empty space by making text noisy.

## File And Naming Conventions

- Keep the original draft unchanged.
- Use clear version names such as `poster revised.pptx`, `poster final.pptx`, `poster final.pdf`, and `poster final.png`.
- Use Markdown files for project guidance and checklists.
- Avoid names that make final, draft, and export files hard to distinguish.
- Keep generated image-task assets under `gptimage2_poster_task/`.
- Store extracted original PPT media under `assets/original_ppt_media/`.
- Store selected source figures under `assets/selected_figures/`.
- Store decomposed poster elements under `assets/split/`.

## Editing Rules

- Before editing a PPTX, create or work from a copy.
- Do not delete useful source pages until their content has been merged or intentionally archived.
- Keep any new scripts small, readable, and task-specific.
- If adding scripts, prefer explicit input/output paths and avoid hidden side effects.
- Do not add unrelated tooling, package managers, or frameworks to this workspace.
- When GPT Image 2 output is unavailable, clearly label any locally generated visual as a preview or fallback, not as a GPT Image 2 result.
- If a provider returns `model_not_found` for image models, record the backend issue and stop formal GPT Image 2 generation until a valid image-capable channel is provided.

## Testing And Validation

- Validate that PPTX files open without missing assets or layout breakage.
- Check for text overflow, object overlap, image distortion, and broken references.
- Export to PDF or image to confirm the final visual state.
- Review readability at full size and reduced zoom.
- Check that all major claims, figures, and images have traceable sources.
- Validate generated poster images are 16:9 and preferably `2560x1440`.
- Validate image-only PPTX and layered-asset PPTX can be opened by `python-pptx` or PowerPoint.
- If PowerPoint or LibreOffice is unavailable from the command line, state that PDF export was not automated.

## Known Pitfalls

- The source deck may contain duplicated content across pages.
- The poster can become too text-heavy if all slide content is copied directly.
- References can consume too much space if they are not compressed.
- Images inside PPTX may be cropped or stretched if reused without checking aspect ratio.
- A visually attractive poster can still fail if the argument structure is unclear.
- Some OpenAI-compatible providers expose only text models through `/models`; this is insufficient for GPT Image 2 slide generation.
- Some chat endpoints may return text such as SVG suggestions rather than actual image payloads.

## Commands

- List files: `Get-ChildItem -Force`
- Fast file listing when available: `rg --files -uu`
- Read text files: `Get-Content -Raw -Encoding UTF8 -LiteralPath <path>`
- Inspect PPTX package entries with ZIP/XML tools before assuming slide contents.
- Validate Python PPTX support: `python -c "from pptx import Presentation; print('ok')"`
- Inspect generated image dimensions with Pillow before using the image in PPT.

## Do Not Include Here

- One-time deadlines.
- Temporary teacher comments that have already been acted on.
- Status updates about completed work.
- Frequently changing plans or task checklists.
- Long third-party documentation copied into the project.
- Personal notes unrelated to maintaining or extending this project.
